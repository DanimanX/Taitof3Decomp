/* ROM 0x150302: probe the object at A4 against the tile map and the object
 * boxes. It takes (D0=word A4+0x46, D1=word A4+0x4A) through 0x0BD8CE (which
 * leaves the hit box word in D0 and its address in A0), then compares the
 * vertical sum word(A4+0x4A)+word(A4+0x54)+word(A4+0x74) against D0; when that
 * sum is above D0 it returns 0. Otherwise it re-probes at (A4+0x46,A4+0x4A)
 * through 0x0BD546: 0 when nothing overlaps, -1 when something does.
 *
 *   150302  d1 = w(A4+0x4A) ; d0 = w(A4+0x46) ; jsr 0x0BD8CE
 *   150310  d2 = w(A4+0x4A) + w(A4+0x54) + w(A4+0x74) ; cmp.w d0,d2
 *   15031E  bgt.w $150338 (return 0)
 *   150322  d1 = w(A4+0x4A) ; d0 = w(A4+0x46) ; jsr 0x0BD546
 *   150330  beq.w $150338 ; moveq #$FF,d0 ; rts
 *   150338  moveq #0,d0 ; rts */
#include "ea_auto.h"

/* bftst (a0){d0:1} at 0x0BD538: the bit offset is the column in D0 (dynamic), counted from the MSB of (a0). */
#define EA_MAP_BIT(m, a0, col) (rd8((m), (a0) + ((uint32_t)(uint16_t)(col) >> 3)) & (0x80u >> ((uint16_t)(col) & 7u)))

/* asr.w: arithmetic right shift of a 16-bit word. */
static uint16_t asr_w(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;

    return s >= 0 ? (uint16_t)(s >> n) : (uint16_t)~((uint16_t)(~v) >> n);
}

/* cmp2.w (ea),Dn: C set when the value is outside the word bounds {lo,hi}
 * stored at ea and ea+2 (the range is reversed when lo > hi, and a value
 * equal to either bound is inside). (Same helper as ea_0BD8CE.c.) */
static int cmp2_w_out(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);
    int16_t s = (int16_t)v;

    return (lo <= hi) ? !(s >= lo && s <= hi) : !(s > hi || s < lo);
}

/* 0x0BD516: map-cell probe. D0 = (D0.w - A5+0x998) >> 2, D1 = (D1.w -
 * A5+0x99A) >> 1; off the map (>= A5+0x99C / A5+0x99E unsigned) it returns
 * D0 = 0 (Z set). Otherwise A0 = *(A5+0x994) + word(A0+D1.w*2) and the result
 * is the top bit of byte (A0): D0.w = 0xFFFF when set, 0 when clear. Returns
 * 1 when that bit is set (Z clear), 0 otherwise.
 *
 *   0BD516  sub.w $998(a5),d0 ; asr.w #2,d0 ; cmp.w $99c(a5),d0 ; bcc $BD542
 *   0BD522  sub.w $99a(a5),d1 ; asr.w #1,d1 ; cmp.w $99e(a5),d1 ; bcc $BD542
 *   0BD52E  ext.l d0 ; movea.l $994(a5),a0 ; adda.w (a0,d1.w*2),a0
 *   0BD538  bftst (a0){0:1} ; sne.b d0 ; ext.w d0 ; rts
 *   0BD542  moveq #0,d0 ; rts */
static int sub_bd516(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)r->d[0], d1 = (uint16_t)r->d[1];
    uint32_t a0;

    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x0998u));        /* 0x0BD516 sub.w */
    d0 = asr_w(d0, 2u);                                 /* 0x0BD51A asr.w #2 */
    if (d0 >= rd16(m, a5 + 0x099Cu)) {                  /* 0x0BD51C cmp.w ; bcc */
        r->d[0] = 0u;                                   /* 0x0BD542 moveq #0,d0 */
        return 0;
    }
    d1 = (uint16_t)(d1 - rd16(m, a5 + 0x099Au));        /* 0x0BD522 sub.w */
    d1 = asr_w(d1, 1u);                                 /* 0x0BD526 asr.w #1 */
    if (d1 >= rd16(m, a5 + 0x099Eu)) {                  /* 0x0BD528 cmp.w ; bcc */
        r->d[0] = 0u;                                   /* 0x0BD542 moveq #0,d0 */
        return 0;
    }

    r->d[0] = (uint32_t)(int32_t)(int16_t)d0;           /* 0x0BD52E ext.l d0 */
    a0 = rd32(m, a5 + 0x0994u);                         /* 0x0BD530 movea.l $994(a5),a0 */
    a0 += (uint32_t)(int32_t)(int16_t)
        rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d1 * 2u); /* 0x0BD534 adda.w (a0,d1.w*2) */
    r->a[0] = a0;

    /* 0x0BD538 bftst (a0){0:1} ; 0x0BD53C sne.b d0 ; 0x0BD53E ext.w d0 */
    if ((EA_MAP_BIT(m, a0, r->d[0])) != 0u) {
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;
        return 1;
    }
    r->d[0] &= 0xFFFF0000u;
    return 0;
}

/* 0x0BD546: map-cell plus object-box probe at (D0.w,D1.w). Saves D0/D1 with
 * movem.w, calls 0x0BD516; a set map cell returns the original D0 with Z
 * clear. Otherwise, when count word 0x41B818 is negative nothing overlaps;
 * else each pointer of the 0x41B81C table is tested box {x 0x34/0x38,
 * y 0x3C/0x3E} -> 1 and box {x 0x24/0x28, y 0x2C/0x2E}, only when +0x24 is
 * non-zero, -> 2; running out of objects -> 0. A0 is left at the last object
 * read. Returns 1 when Z is set at its rts (D0 == 0), 0 otherwise.
 *
 *   0BD546  movem.w d0-d1,-(a7) ; bsr.b $BD516 ; movem.w (a7)+,d0-d1
 *   0BD550  bne.b $BD59C ; tst.w $41B818 ; bmi.b $BD59A
 *   0BD55A  movem.l d2/a1,-(a7) ; d2 = w(0x41B818) ; a1 = 0x41B81C
 *   0BD56A  a0 = (a1)+ ; cmp2.w $34(a0),d0 ; bcs ; cmp2.w $3c(a0),d1 ; bcc $BD5A6
 *   0BD57C  tst.l $24(a0) ; beq ; cmp2.w $24(a0),d0 ; bcs ; cmp2.w $2c(a0),d1 ; bcc $BD59E
 *   0BD592  dbra d2,$BD56A ; restore ; moveq #0,d0
 *   0BD59E  restore ; moveq #2,d0 ; 0x0BD5A6 restore ; moveq #1,d0 */
static int sub_bd546(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t d0w = (uint16_t)r->d[0], d1w = (uint16_t)r->d[1];
    uint32_t d2, a0;
    int hit;

    r->a[7] = sp - 4u;                                  /* 0x0BD546 movem.w d0-d1,-(a7) */
    wr16(m, r->a[7] + 2u, d1w);
    wr16(m, r->a[7] + 0u, d0w);
    push_long(m, r, 0x0BD54Cu);                         /* 0x0BD54A bsr.b $BD516 */
    hit = sub_bd516(m, r);
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)(rd16(m, r->a[7] + 0u)); /* 0x0BD54C movem.w (a7)+,d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)(uint16_t)(rd16(m, r->a[7] + 2u));
    r->a[7] += 4u;

    if (hit)                                            /* 0x0BD550 bne.b $BD59C */
        return 0;

    if ((int16_t)rd16(m, 0x0041B818u) < 0)              /* 0x0BD552 tst.w ; bmi.b $BD59A */
        return 1;                                       /* 0x0BD59A moveq #0,d0 */

    r->a[7] -= 8u;                                      /* 0x0BD55A movem.l d2/a1,-(a7) */
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 0u, r->d[2]);
    d2 = rd16(m, 0x0041B818u);                          /* 0x0BD55E move.w $41b818.l,d2 */
    r->a[1] = 0x0041B81Cu;                              /* 0x0BD564 lea.l $41b81c.l,a1 */

    for (;;) {
        a0 = rd32(m, r->a[1]);                          /* 0x0BD56A movea.l (a1)+,a0 */
        r->a[1] += 4u;
        r->a[0] = a0;
        if (!cmp2_w_out(m, a0 + 0x0034u, (uint16_t)r->d[0])) {   /* 0x0BD56C bcs */
            if (!cmp2_w_out(m, a0 + 0x003Cu, (uint16_t)r->d[1])) /* 0x0BD574 bcc */
                goto ret_nonzero;                       /* 0x0BD5A6 moveq #1,d0 */
        }
        if (rd32(m, a0 + 0x0024u) != 0u) {              /* 0x0BD57C tst.l $24(a0) */
            if (!cmp2_w_out(m, a0 + 0x0024u, (uint16_t)r->d[0])) {   /* 0x0BD582 bcs */
                if (!cmp2_w_out(m, a0 + 0x002Cu, (uint16_t)r->d[1])) /* 0x0BD58A bcc */
                    goto ret_nonzero;                   /* 0x0BD59E moveq #2,d0 */
            }
        }
        if ((uint16_t)d2 == 0u)                         /* 0x0BD592 dbra d2,$BD56A */
            break;
        d2 = (uint16_t)(d2 - 1u);
    }

    /* 0x0BD596 movem.l (a7)+,d2/a1 ; 0x0BD59A moveq #0,d0 */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    return 1;

ret_nonzero:
    /* 0x0BD59E/0x0BD5A6 movem.l (a7)+,d2/a1 ; moveq #2/#1,d0 ; rts */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    return 0;
}

int Ea_150302(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, d2;

    d1 = set_word(r->d[1], rd16(m, a4 + 0x004Au));      /* 0x150302 move.w $4a(a4),d1 */
    d0 = set_word(r->d[0], rd16(m, a4 + 0x0046u));      /* 0x150306 move.w $46(a4),d0 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x150310u);                         /* 0x15030A jsr $0BD8CE */
    if (Ea_0BD8CE(m, r) < 0)
        return -1;

    d2 = set_word(r->d[2], rd16(m, a4 + 0x004Au));      /* 0x150310 move.w $4a(a4),d2 */
    d2 = set_word(d2, (uint16_t)(d2 + rd16(m, a4 + 0x0054u))); /* 0x150314 add.w */
    d2 = set_word(d2, (uint16_t)(d2 + rd16(m, a4 + 0x0074u))); /* 0x150318 add.w */
    r->d[2] = d2;
    if ((int16_t)(uint16_t)d2 > (int16_t)(uint16_t)r->d[0]) { /* 0x15031C cmp.w d0,d2 ; bgt */
        r->d[0] = 0u;                                   /* 0x150338 moveq #0,d0 */
        r->a[7] += 4u;                                  /* 0x15033A rts */
        return 0;
    }

    d1 = set_word(r->d[1], rd16(m, a4 + 0x004Au));      /* 0x150322 move.w $4a(a4),d1 */
    d0 = set_word(r->d[0], rd16(m, a4 + 0x0046u));      /* 0x150326 move.w $46(a4),d0 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x150330u);                         /* 0x15032A jsr $0BD546 */
    if (!sub_bd546(m, r))                               /* 0x150330 beq.w $150338 */
        r->d[0] = 0xFFFFFFFFu;                          /* 0x150334 moveq #$ff,d0 */
    else
        r->d[0] = 0u;                                   /* 0x150338 moveq #0,d0 */
    r->a[7] += 4u;                                      /* 0x15033A rts */
    return 0;
}
