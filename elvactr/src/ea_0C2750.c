/* ROM 0x0C2750: object-in-the-way test for the object at A4 - the gate
 * 0x0C29C0 (word at A4+0x6A picks A4+0x36 or A4+0x34) returns 0xFFFFFFFF
 * when it is set, otherwise the 0x0C2776 three-probe box test runs and its
 * result is complemented: 0 = free, 0xFFFF0000 = blocked. */
#include "ea_auto.h"

/* asr.w: arithmetic right shift of a 16-bit word (rounds towards -inf). */
static uint16_t asr16(uint16_t v, unsigned n)
{
    return (uint16_t)((int16_t)v >> n);
}

/* cmp2.w (ea),Dn: true when v is outside the signed word bounds {lo,hi}. */
static int outside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);
    return (int16_t)v < lo || (int16_t)v > hi;
}

/* 0x0BD516: map the screen point (D0.w,D1.w) through the scroll origin/size
 * words at A5+0x998/0x99A/0x99C/0x99E, fetch the signed word offset from the
 * table pointer at A5+0x994 and test the D0-th bit (1 = solid) of that row.
 * D0.w = 0xFFFF when that bit is set, 0 when clear or when either
 * half of the point is outside the size words.  Returns 1 when the exit
 * leaves Z clear (i.e. D0.w != 0), which is what 0x0BD546's bne reads. */
static int h_BD516(const f3mem_t *m, uint32_t a5, uint32_t *d0p, uint32_t *d1p,
                   uint32_t *a0p)
{
    uint32_t d0 = *d0p, d1 = *d1p, a0 = *a0p;
    uint32_t ea;
    int32_t idx;
    int bit;

    d0 = set_word(d0,                                   /* 0x0BD516 sub.w $998(a5),d0 */
                  (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u)));
    d0 = set_word(d0, asr16((uint16_t)d0, 2));          /* 0x0BD51A asr.w #2 */
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu)) {        /* 0x0BD51C cmp.w ; 0x0BD520 bcc */
        *d0p = 0u;                                      /* 0x0BD542 moveq #0,d0 */
        *d1p = d1;
        *a0p = a0;
        return 0;
    }

    d1 = set_word(d1,                                   /* 0x0BD522 sub.w $99a(a5),d1 */
                  (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x099Au)));
    d1 = set_word(d1, asr16((uint16_t)d1, 1));          /* 0x0BD526 asr.w #1 */
    if ((uint16_t)d1 >= rd16(m, a5 + 0x099Eu)) {        /* 0x0BD528 cmp.w ; 0x0BD52C bcc */
        *d0p = 0u;                                      /* 0x0BD542 moveq #0,d0 */
        *d1p = d1;
        *a0p = a0;
        return 0;
    }

    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;      /* 0x0BD52E ext.l d0 */
    a0 = rd32(m, a5 + 0x0994u);                         /* 0x0BD530 movea.l $994(a5),a0 */
    a0 += (uint32_t)(int32_t)(int16_t)                  /* 0x0BD534 adda.w (a0,d1.w*2),a0 */
          rd16(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1 * 2u);

    /* 0x0BD538 bftst (a0){D0:1}: extension word 0x0801 selects the register
     * offset field (D0, the ext.l'd cell index) and a width of one bit, so the
     * row pointed at by A0 is a bitmap with one bit per cell, numbered from the
     * MSB of its first byte.
     * 0x0BD53C sne.b d0 ; 0x0BD53E ext.w d0 */
    idx = (int32_t)d0;
    ea = a0 + (uint32_t)(idx / 8);
    bit = idx % 8;
    if (bit < 0) {
        bit += 8;
        ea -= 1u;
    }
    d0 = set_word(d0, (rd8(m, ea) & (0x80u >> (unsigned)bit)) ? 0xFFFFu : 0x0000u);

    *d0p = d0;
    *d1p = d1;
    *a0p = a0;
    return (uint16_t)d0 != 0u;
}

/* 0x0BD546: probe the object grid for the point (D0.w,D1.w) - 0 = nothing,
 * 1 = body box hit, 2 = the extra box at A0+0x24/0x2C hits.  D0/D1 words and
 * D2/A1 are restored by its movem saves.  Returns 1 when the exit leaves Z
 * clear (D0.w != 0 / the tile probe was out of range), the caller's bne. */
static int h_BD546(const f3mem_t *m, f3regs_t *r, uint32_t *d0p, uint32_t *d1p,
                   uint32_t *a0p)
{
    uint32_t d0 = *d0p, d1 = *d1p, a0 = *a0p;
    uint16_t s0 = (uint16_t)d0, s1 = (uint16_t)d1;
    uint32_t d2, a1;
    int zclear;

    /* 0x0BD546 movem.w d0-d1,-(a7) ; 0x0BD54A bsr 0xBD516 ;
     * 0x0BD54C movem.w (a7)+,d0-d1 (movem leaves the flags alone) */
    zclear = h_BD516(m, r->a[5], &d0, &d1, &a0);
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)(s0);
    d1 = (uint32_t)(int32_t)(int16_t)(uint16_t)(s1);
    r->a[7] += 4u;                                      /* rts */
    if (zclear) {                                       /* 0x0BD550 bne $bd59c */
        *d0p = d0; *d1p = d1; *a0p = a0;
        return 1;
    }

    if ((int16_t)rd16(m, 0x41B818u) < 0) {              /* 0x0BD552 tst.w ; 0x0BD558 bmi */
        *d0p = 0u;                                      /* 0x0BD59A moveq #0,d0 */
        *d1p = d1;
        *a0p = a0;
        return 0;
    }

    d2 = rd16(m, 0x41B818u);                            /* 0x0BD55E move.w $41b818,d2 */
    a1 = 0x41B81Cu;                                     /* 0x0BD564 lea $41b81c,a1 */
    for (;;) {
        a0 = rd32(m, a1);                               /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        if (!outside(m, a0 + 0x0034u, s0)) {            /* 0x0BD56C cmp2.w $34(a0),d0 */
            if (!outside(m, a0 + 0x003Cu, s1)) {        /* 0x0BD574 cmp2.w $3c(a0),d1 */
                *d0p = 1u; *d1p = d1; *a0p = a0;        /* 0x0BD5A6 moveq #1,d0 */
                return 1;
            }
        }
        if (rd32(m, a0 + 0x0024u) != 0u) {              /* 0x0BD57C tst.l $24(a0) ; beq */
            if (!outside(m, a0 + 0x0024u, s0)) {        /* 0x0BD582 cmp2.w $24(a0),d0 */
                if (!outside(m, a0 + 0x002Cu, s1)) {    /* 0x0BD58A cmp2.w $2c(a0),d1 */
                    *d0p = 2u; *d1p = d1; *a0p = a0;    /* 0x0BD59E moveq #2,d0 */
                    return 1;
                }
            }
        }
        if (d2 == 0u) {                                 /* 0x0BD592 dbra d2 */
            *d0p = 0u;                                  /* 0x0BD59A moveq #0,d0 */
            *d1p = d1;
            *a0p = a0;
            return 0;
        }
        d2--;
    }
}

/* 0x0C29C0: D0.w = 0xFFFF when the word at A4+0x36 (A4+0x34 when A4+0x6A is
 * set) has its sign bit, else 0.  Returns 1 when D0.w != 0 (Z clear). */
static int s_0C29C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0];
    int16_t k;
    uint8_t b;
    uint16_t w;

    b = (rd16(m, a4 + 0x006Au) != 0u) ? 0xFFu : 0x00u;  /* 0x0C29C0 tst.w ; 0x0C29C4 sne.b */
    k = (int16_t)(int8_t)b;                             /* 0x0C29C6 ext.w d0 */
    d0 = (d0 & 0xFFFFFF00u) | b;
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)k;
    w = rd16(m, a4 + 0x0036u                         /* 0x0C29C8 tst.w $36(a4,d0.w) */
             + (uint32_t)(int32_t)k * 2u);
    b = (w & 0x8000u) ? 0xFFu : 0x00u;                  /* 0x0C29CC smi.b d0 */
    k = (int16_t)(int8_t)b;                             /* 0x0C29CE ext.w d0 */
    d0 = (d0 & 0xFFFFFF00u) | b;
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)k;

    r->d[0] = d0;
    r->a[7] += 4u;                                      /* 0x0C29D0 rts */
    return (uint16_t)d0 != 0u;
}

/* 0x0C2776: build the probe point from A4+0xE2 (width/height offsets added),
 * clamp it to A4+0xE0 and probe (D2 warped by A4+0xA0, D3 = the clamped
 * coordinate + A4+0xA4 - 1) at D1-1, D1 and D1+2; 0 proves a free box,
 * 0xFFFFFFFF any blocked probe. */
static void s_0C2776(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0 = r->a[0];
    uint16_t off;

    d2 = set_word(d2, rd16(m, a4 + 0x00E2u));           /* 0x0C2776 move.w $e2(a4),d2 */
    d3 = set_word(d3, rd16(m, a4 + 0x004Eu));           /* 0x0C277A move.w $4e(a4),d3 */
    off = rd16(m, 0x0C2770u +                            /* 0x0C277E move.w $c2770(pc,d3.w),d3 */
               (uint32_t)(int32_t)(int16_t)(uint16_t)d3 * 2u);
    d3 = set_word(d3, off);
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + off));  /* 0x0C2782 add.w d3,d2 */
    if (rd16(m, a4 + 0x006Au) != 0u) {                  /* 0x0C2784 tst.w ; 0x0C2788 beq */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 - off)); /* 0x0C278A sub.w d3,d2 */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 - off)); /* 0x0C278C sub.w d3,d2 */
    }
    d3 = set_word(d3, rd16(m, a4 + 0x00DCu));           /* 0x0C278E move.w $dc(a4),d3 */
    if ((int16_t)(uint16_t)d3                        /* 0x0C2792 cmp.w $e0(a4),d3 ; 0x0C2796 bge */
        < (int16_t)rd16(m, a4 + 0x00E0u))
        d3 = set_word(d3, rd16(m, a4 + 0x00E0u));       /* 0x0C2798 move.w $e0(a4),d3 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2        /* 0x0C279C add.w $a0(a4),d2 */
                  + rd16(m, a4 + 0x00A0u)));
    d3 = set_word(d3, (uint16_t)((uint16_t)d3        /* 0x0C27A0 add.w $a4(a4),d3 */
                  + rd16(m, a4 + 0x00A4u)));
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 - 1u));   /* 0x0C27A4 subq.w #1,d3 */

    d1 = set_word(d1, (uint16_t)d3);                    /* 0x0C27A6 move.w d3,d1 */
    d0 = set_word(d0, (uint16_t)d2);                    /* 0x0C27A8 move.w d2,d0 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u));   /* 0x0C27AA subq.w #1,d1 */
    push_long(m, r, 0x0C27B2u);                         /* 0x0C27AC jsr $bd546 */
    if (h_BD546(m, r, &d0, &d1, &a0))                   /* 0x0C27B2 bne $c27c4 */
        goto ret_m1;

    d1 = set_word(d1, (uint16_t)d3);                    /* 0x0C27B4 move.w d3,d1 */
    d0 = set_word(d0, (uint16_t)d2);                    /* 0x0C27B6 move.w d2,d0 */
    push_long(m, r, 0x0C27BEu);                         /* 0x0C27B8 jsr $bd546 */
    if (h_BD546(m, r, &d0, &d1, &a0))                   /* 0x0C27BE beq $c27c8 */
        goto ret_m1;                                    /* 0x0C27C0 moveq #$ff,d0 */

    d1 = set_word(d1, (uint16_t)d3);                    /* 0x0C27C8 move.w d3,d1 */
    d0 = set_word(d0, (uint16_t)d2);                    /* 0x0C27CA move.w d2,d0 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 2u));   /* 0x0C27CC addq.w #2,d1 */
    push_long(m, r, 0x0C27D4u);                         /* 0x0C27CE jsr $bd546 */
    if (h_BD546(m, r, &d0, &d1, &a0))                   /* 0x0C27D4 beq.w $c27dc */
        goto ret_m1;                                    /* 0x0C27D8 moveq #$ff,d0 */

    d0 = 0u;                                            /* 0x0C27DC moveq #0,d0 */
    goto done;

ret_m1:
    d0 = 0xFFFFFFFFu;                                   /* 0x0C27C0/0x0C27C4/0x0C27D8 moveq #$ff,d0 */
done:
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[7] += 4u;                                      /* 0x0C27DE rts */
}

int Ea_0C2750(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    push_long(m, r, 0x0C2756u);                         /* 0x0C2750 jsr $c29c0 */
    if (s_0C29C0(m, r)) {                               /* 0x0C2756 bne.b $c2762 */
        r->d[0] = 0xFFFFFFFFu;                          /* 0x0C2762 moveq #$ff,d0 */
        r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0008u);
        r->a[7] = sp + 4u;                              /* 0x0C2764 rts */
        return 0;
    }

    push_long(m, r, 0x0C275Eu);                         /* 0x0C2758 jsr $c2776 */
    s_0C2776(m, r);
    {
        uint16_t nw = (uint16_t)~(uint16_t)r->d[0];     /* 0x0C275E not.w d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | nw;
        r->sr = (uint16_t)((r->sr & ~0x000Fu) | ((nw & 0x8000u) ? 0x0008u : 0u) | (nw == 0u ? 0x0004u : 0u));
    }
    r->a[7] = sp + 4u;                                  /* 0x0C2760 rts */
    return 0;
}
