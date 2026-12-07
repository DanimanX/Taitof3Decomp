/* ROM 0x15FB36: object step for the "screen-enter"/attack state. It first
 * probes 0x150302 and, when something blocks, restarts the script at 0x15F956
 * (+0x1C = 0x15F956, +0x20 = A4+0x34, +0x44 = 0). Then it rebuilds the box at
 * A5-0xAE4..-0xADC from the object's +0x70..+0x78 / +0x46+0x52,+0x4A+0x54
 * through 0x1503F8, raises bit 1 of the flag byte A5-0xAD8 and draws the box
 * (0x0A66FE -> 0x0A6854 record scan, plus 0x0A6ACE when bit 0 is set), and
 * finally tail-jumps to the generic object step 0x003AAC.
 *
 *   15FB36  jsr $150302 ; beq.w $15FB54
 *   15FB40  move.l #$15F956,$1c(a4) ; lea $34(a4),a0 ; move.l a0,$20(a4) ; clr.w $44(a4)
 *   15FB54  lea $3794(a5),a2 ; jsr $1503F8 ; bset.b #1,-$ad8(a5) ; jsr $A66FE
 *   15FB6A  jmp $3AAC.l */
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
 * stored at ea and ea+2. */
static int cmp2_w_out(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);
    int16_t s = (int16_t)v;

    return (lo <= hi) ? !(s >= lo && s <= hi) : !(s > hi || s < lo);
}

/* 0x0BD516: map-cell probe. Returns 1 when the top bit of the probed byte is
 * set (Z clear), 0 when the cell is clear or the position is off the map. */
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

/* 0x0BD546: map-cell plus object-box probe at (D0.w,D1.w). A set map cell (or
 * an overlapping box) returns non-zero with Z clear; an overlap is 1 for box
 * {0x34,0x3C} and 2 for the +0x24 non-zero box {0x24,0x2C}. A0 is left at the
 * last object read. Returns 1 when Z is set at its rts (D0 == 0). */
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
        return 1;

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
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    return 0;
}

/* 0x150302 (same verified body as ea_150302.c): probe the object at A4 against
 * the tile map and the object boxes; D0 = 0 when the vertical sum passes or
 * nothing overlaps, 0xFFFFFFFF when something does. */
static void sub_150302(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, d2;

    d1 = set_word(r->d[1], rd16(m, a4 + 0x004Au));      /* 0x150302 */
    d0 = set_word(r->d[0], rd16(m, a4 + 0x0046u));      /* 0x150306 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x150310u);                         /* 0x15030A jsr $0BD8CE */
    if (Ea_0BD8CE(m, r) < 0) {
        r->d[0] = 0u;
        return;
    }

    d2 = set_word(r->d[2], rd16(m, a4 + 0x004Au));      /* 0x150310 */
    d2 = set_word(d2, (uint16_t)(d2 + rd16(m, a4 + 0x0054u)));
    d2 = set_word(d2, (uint16_t)(d2 + rd16(m, a4 + 0x0074u)));
    r->d[2] = d2;
    if ((int16_t)(uint16_t)d2 > (int16_t)(uint16_t)r->d[0]) { /* 0x15031C bgt */
        r->d[0] = 0u;                                   /* 0x150338 moveq #0,d0 */
        r->a[7] += 4u;
        return;
    }

    d1 = set_word(r->d[1], rd16(m, a4 + 0x004Au));      /* 0x150322 */
    d0 = set_word(r->d[0], rd16(m, a4 + 0x0046u));      /* 0x150326 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x150330u);                         /* 0x15032A jsr $0BD546 */
    if (!sub_bd546(m, r))                               /* 0x150330 beq.w $150338 */
        r->d[0] = 0xFFFFFFFFu;                          /* 0x150334 moveq #$ff,d0 */
    else
        r->d[0] = 0u;                                   /* 0x150338 moveq #0,d0 */
    r->a[7] += 4u;                                      /* 0x15033A rts */
}

/* 0x1503F8: rebuild the screen-space box at A5-0xAE4..-0xADC (x0, x1, y0, y1,
 * origin x) from the sprite extent +0x70/+0x72 (or the +0x74..+0x78 pair) and
 * the object origin +0x46/+0x4A + +0x52/+0x54, clear the flag byte
 * A5-0xAD8 and raise its bit 2 when +0xCC is set. */
static void sub_1503f8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d1;

    if (rd16(m, a4 + 0x00ACu) != 0u)                    /* 0x1503F8 tst.w $ac(a4) */
        d0 = set_word(r->d[0], rd16(m, a4 + 0x0072u));  /* 0x150404 */
    else
        d0 = set_word(r->d[0], rd16(m, a4 + 0x0070u));  /* 0x1503FE */
    wr16(m, a5 - 0x0AE4u, (uint16_t)d0);                /* 0x150408 */
    d0 = set_word(d0, (uint16_t)(d0 + rd16(m, a4 + 0x0076u))); /* 0x15040C add.w */
    wr16(m, a5 - 0x0AE2u, (uint16_t)d0);                /* 0x150410 */
    d0 = set_word(d0, rd16(m, a4 + 0x0074u));           /* 0x150414 */
    wr16(m, a5 - 0x0AE0u, (uint16_t)d0);                /* 0x150418 */
    d0 = set_word(d0, (uint16_t)(d0 + rd16(m, a4 + 0x0078u))); /* 0x15041C add.w */
    wr16(m, a5 - 0x0ADEu, (uint16_t)d0);                /* 0x150420 */
    d0 = set_word(d0, rd16(m, a4 + 0x0046u));           /* 0x150424 */
    d1 = set_word(r->d[1], rd16(m, a4 + 0x004Au));      /* 0x150428 */
    d0 = set_word(d0, (uint16_t)(d0 + rd16(m, a4 + 0x0052u))); /* 0x15042C add.w */
    d1 = set_word(d1, (uint16_t)(d1 + rd16(m, a4 + 0x0054u))); /* 0x150430 add.w */
    wr16(m, a5 - 0x0ADCu, (uint16_t)d0);                /* 0x150434 */
    wr16(m, a5 - 0x0AE4u, (uint16_t)(rd16(m, a5 - 0x0AE4u) + (uint16_t)d0)); /* 0x150438 */
    wr16(m, a5 - 0x0AE2u, (uint16_t)(rd16(m, a5 - 0x0AE2u) + (uint16_t)d0)); /* 0x15043C */
    wr16(m, a5 - 0x0AE0u, (uint16_t)(rd16(m, a5 - 0x0AE0u) + (uint16_t)d1)); /* 0x150440 */
    wr16(m, a5 - 0x0ADEu, (uint16_t)(rd16(m, a5 - 0x0ADEu) + (uint16_t)d1)); /* 0x150444 */
    wr16(m, a5 - 0x0AD8u, 0u);                          /* 0x150448 move.w #$0,-$ad8(a5) */
    if (rd16(m, a4 + 0x00CCu) != 0u)                    /* 0x15044E tst.w $cc(a4) */
        wr8(m, a5 - 0x0AD8u, (uint8_t)(rd8(m, a5 - 0x0AD8u) | 0x04u)); /* 0x150456 bset.b #2 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                                      /* 0x15045C rts */
}

/* 0x0A6870: test the D0..D5 window against record A0's box at +0x0..+0x6 or,
 * when it misses, against +0x8..+0xE. A hit rewrites the +0x10 flag byte with
 * D5.b (plus bit 3 while A5-0xAD8 has bit 2). */
static void sub_a6870(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a5 = r->a[5];
    uint16_t d0 = (uint16_t)r->d[0], d1 = (uint16_t)r->d[1];
    uint16_t d2 = (uint16_t)r->d[2], d3 = (uint16_t)r->d[3];
    uint8_t f;

    if ((int16_t)d0 > (int16_t)rd16(m, a0 + 0x02u) ||   /* 0x0A6870 bgt */
        (int16_t)d1 > (int16_t)rd16(m, a0 + 0x06u) ||   /* 0x0A6876 bgt */
        (int16_t)d2 < (int16_t)rd16(m, a0 + 0x00u) ||   /* 0x0A687C blt */
        (int16_t)d3 < (int16_t)rd16(m, a0 + 0x04u))     /* 0x0A6880 blt */
        goto box2;

    /* 0x0A6886..0x0A6898: bset #2, bclr #0, bclr #1, then move.b d5 overwrites
     * the byte. */
    f = (uint8_t)(rd8(m, a0 + 0x10u) | 0x04u);
    f = (uint8_t)(f & ~0x01u);
    f = (uint8_t)(f & ~0x02u);
    f = (uint8_t)r->d[5];
    wr8(m, a0 + 0x10u, f);
    if ((rd8(m, a5 - 0x0AD8u) & 0x04u) != 0u)           /* 0x0A689C btst.b #2 */
        wr8(m, a0 + 0x10u, (uint8_t)(f | 0x08u));       /* 0x0A68A4 bset.b #3 */
    r->a[7] += 4u;                                      /* 0x0A68AA rts */
    return;

box2:
    if ((int16_t)d0 > (int16_t)rd16(m, a0 + 0x0Au) ||   /* 0x0A68AC bgt */
        (int16_t)d1 > (int16_t)rd16(m, a0 + 0x0Eu) ||   /* 0x0A68B2 bgt */
        (int16_t)d2 < (int16_t)rd16(m, a0 + 0x08u) ||   /* 0x0A68B8 blt */
        (int16_t)d3 < (int16_t)rd16(m, a0 + 0x0Cu)) {   /* 0x0A68BE blt */
        r->a[7] += 4u;                                  /* 0x0A68E8 rts */
        return;
    }
    /* 0x0A68C4..0x0A68D6: bset #2, bset #0, bclr #1, then move.b d5. */
    f = (uint8_t)(rd8(m, a0 + 0x10u) | 0x04u);
    f = (uint8_t)(f | 0x01u);
    f = (uint8_t)(f & ~0x02u);
    f = (uint8_t)r->d[5];
    wr8(m, a0 + 0x10u, f);
    if ((rd8(m, a5 - 0x0AD8u) & 0x04u) != 0u)           /* 0x0A68DA btst.b #2 */
        wr8(m, a0 + 0x10u, (uint8_t)(f | 0x08u));       /* 0x0A68E2 bset.b #3 */
    r->a[7] += 4u;                                      /* 0x0A68E8 rts */
}

/* 0x0A6854: walk the 0x60 records of 0x18 bytes at A5-0x1568 (0x406A98) and
 * hand every in-use one (+0x13 non-zero) to 0x0A6870. A0 ends past the last
 * record and D7 at 0xFFFF. */
static void sub_a6854(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x1568u;                         /* 0x0A6854 lea -$1568(a5),a0 */
    uint32_t d7 = set_word(r->d[7], 0x5Fu);             /* 0x0A6858 moveq #$5f,d7 */

    for (;;) {
        if (rd8(m, a0 + 0x13u) != 0u) {                 /* 0x0A685A tst.b $13(a0) ; beq */
            r->a[0] = a0;
            push_long(m, r, 0x0A6866u);                 /* 0x0A6862 bsr.w $A6870 */
            sub_a6870(m, r);
        }
        a0 += 0x18u;                                    /* 0x0A6866 lea $18(a0),a0 */
        if ((uint16_t)d7 == 0u)                         /* 0x0A686A dbra d7,$A685A */
            break;
        d7 = set_word(d7, (uint16_t)((uint16_t)d7 - 1u));
    }

    r->d[7] = d7;
    r->a[0] = a0;
    r->a[7] += 4u;                                      /* 0x0A686E rts */
}

/* 0x0A6ACE: walk the 0x10 records of 0x20 bytes at A5-0xA6A and mark the +0xE
 * word 0xFFFF for every non-empty record whose (+4,+8) word falls inside the
 * A5-0xAE4 / A5-0xAE0 boxes (cmp2.w). A0 ends past the last record. */
static void sub_a6ace(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x0A6Au;                         /* 0x0A6ACE lea -$a6a(a5),a0 */
    uint32_t d7 = set_word(r->d[7], 15u);               /* 0x0A6AD2 move.w #$f,d7 */
    uint16_t d0 = (uint16_t)r->d[0], d1 = (uint16_t)r->d[1];

    for (;;) {
        if (rd32(m, a0) != 0u) {                        /* 0x0A6AD6 tst.l (a0) */
            d0 = rd16(m, a0 + 0x04u);                   /* 0x0A6ADA move.w $4(a0),d0 */
            d1 = rd16(m, a0 + 0x08u);                   /* 0x0A6ADE move.w $8(a0),d1 */
            if (!cmp2_w_out(m, a5 - 0x0AE4u, d0) &&     /* 0x0A6AE2 cmp2.w ; bcs */
                !cmp2_w_out(m, a5 - 0x0AE0u, d1))       /* 0x0A6AEA cmp2.w ; bcs */
                wr16(m, a0 + 0x0Eu, 0xFFFFu);           /* 0x0A6AF2 move.w #$ffff,$e(a0) */
        }
        a0 += 0x20u;                                    /* 0x0A6AF8 lea $20(a0),a0 */
        if ((uint16_t)d7 == 0u)                         /* 0x0A6AFC dbra d7,$A6AD6 */
            break;
        d7 = set_word(d7, (uint16_t)((uint16_t)d7 - 1u));
    }

    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[7] += 4u;                                      /* 0x0A6B00 rts */
}

/* 0x0A66FE: draw the A5-0xAE4 box. D5 carries 0x10 / 0x40 from bits 0 and 1 of
 * the A5-0xAD8 flag byte; 0x0A6854 stamps the box into every in-use record and
 * 0x0A6ACE (bit 0 only) marks the 0xA6A table entries inside it. D2-D5/D7 are
 * saved, D0/D1 are not.
 *
 *   0A66FE  movem.l d2-d5/d7,-(a7) ; d0 = w(-$ae4) ; d1 = w(-$ae0)
 *           d2 = w(-$ae2) ; d3 = w(-$ade) ; d4 = w(-$adc) ; clr.w d5
 *   0A6718  btst.b #0,-$ad8(a5) ; ori.w #$10,d5 ; btst.b #1 -> ori.w #$40,d5
 *   0A6730  bsr.w $A6854 ; btst.b #0 -> bsr.w $A6ACE
 *   0A6740  movem.l (a7)+,d2-d5/d7 ; rts */
static void sub_a66fe(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d5;

    /* 0x0A66FE movem.l d2-d5/d7,-(a7): D7 first down to D2. */
    r->a[7] = sp - 20u;
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->d[4]);
    wr32(m, r->a[7] + 12u, r->d[5]);
    wr32(m, r->a[7] + 16u, r->d[7]);

    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x0AE4u)); /* 0x0A6702 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x0AE0u)); /* 0x0A6706 */
    r->d[2] = set_word(r->d[2], rd16(m, a5 - 0x0AE2u)); /* 0x0A670A */
    r->d[3] = set_word(r->d[3], rd16(m, a5 - 0x0ADEu)); /* 0x0A670E */
    r->d[4] = set_word(r->d[4], rd16(m, a5 - 0x0ADCu)); /* 0x0A6712 */
    d5 = 0u;                                            /* 0x0A6716 clr.w d5 */
    r->d[5] = set_word(r->d[5], 0u);
    if ((rd8(m, a5 - 0x0AD8u) & 0x01u) != 0u)           /* 0x0A6718 btst.b #0 */
        d5 = set_word(d5, (uint16_t)(d5 | 0x0010u));    /* 0x0A6720 ori.w #$10,d5 */
    if ((rd8(m, a5 - 0x0AD8u) & 0x02u) != 0u)           /* 0x0A6724 btst.b #1 */
        d5 = set_word(d5, (uint16_t)(d5 | 0x0040u));    /* 0x0A672C ori.w #$40,d5 */
    r->d[5] = d5;

    push_long(m, r, 0x0A6734u);                         /* 0x0A6730 bsr.w $A6854 */
    sub_a6854(m, r);

    if ((rd8(m, a5 - 0x0AD8u) & 0x01u) != 0u) {         /* 0x0A6734 btst.b #0 */
        push_long(m, r, 0x0A6740u);                     /* 0x0A673C bsr.w $A6ACE */
        sub_a6ace(m, r);
    }

    /* 0x0A6740 movem.l (a7)+,d2-d5/d7 */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->d[5] = rd32(m, r->a[7] + 12u);
    r->d[7] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp;
    r->a[7] += 4u;                                      /* 0x0A6744 rts */
}

int Ea_15FB36(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0;

    push_long(m, r, 0x15FB3Cu);                         /* 0x15FB36 jsr $150302 */
    sub_150302(m, r);
    if (r->d[0] != 0u) {                                /* 0x15FB3C beq.w $15FB54 */
        wr32(m, a4 + 0x001Cu, 0x0015F956u);             /* 0x15FB40 */
        a0 = a4 + 0x0034u;                              /* 0x15FB48 lea $34(a4),a0 */
        r->a[0] = a0;
        wr32(m, a4 + 0x0020u, a0);                      /* 0x15FB4C move.l a0,$20(a4) */
        wr16(m, a4 + 0x0044u, 0u);                      /* 0x15FB50 clr.w $44(a4) */
    }

    r->a[2] = a5 + 0x3794u;                             /* 0x15FB54 lea $3794(a5),a2 */
    push_long(m, r, 0x15FB5Eu);                         /* 0x15FB58 jsr $1503F8 */
    sub_1503f8(m, r);
    wr8(m, a5 - 0x0AD8u, (uint8_t)(rd8(m, a5 - 0x0AD8u) | 0x02u)); /* 0x15FB5E bset.b #1 */
    push_long(m, r, 0x15FB6Au);                         /* 0x15FB64 jsr $A66FE */
    sub_a66fe(m, r);

    return Ea_003AAC(m, r);                             /* 0x15FB6A jmp $3AAC.l */
}
