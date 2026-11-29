/* ROM 0x14F440: object hit test around a probe point. The word at SP+6 must
 * reach the object's +0x66 threshold, the (word SP+4, word SP+6) probe through
 * 0x0BD8CE must come back at or below that threshold, and the object's box
 * baseline +0xBA shifted by 8 has to lie inside the bounds word pair at SP+0xC
 * of its own depth (a zero distance counts as 1). Returns that depth in D0.w
 * (D0.l = 0 on every miss) and restores D1, D2 and A1.
 *
 *   14F440  movem.l d1-d2/a1,-(a7)      frame: 4(SP) x, 6(SP) y, 8(SP) object,
 *                                        0xC(SP) depth bounds {lo,hi}
 *   14F444  D0 = word SP+6 ; A1 = long SP+8 ; D2 = word A1+0x66
 *   14F450  miss when D0.w <  D2.w (signed)
 *   14F456  D1 = D0 ; D0 = word SP+4 ; 0x0BD8CE(D0, D1) probes the map/objects
 *   14F462  miss when D2.w <  D0.w (signed)
 *   14F468  D0 = A1+0xBA + 8 - word SP+4 ; D1 = D0 ; if zero, D0 = 1
 *   14F47C  cmp2.w: miss when D1.w is outside {word SP+0xC, word SP+0xE}
 *   14F486  restore D1/D2/A1 ; rts
 *   14F48C  D0 = 0 ; restore D1/D2/A1 ; rts
 *

 * D0's high half is whatever 0x0BD8CE leaves above the word ops, except on the
 * miss path, where moveq clears the whole long. */
#include "ea_auto.h"

/* cmp2.w (ea),Dn: C set when the value is outside the word bounds {lo,hi}
 * stored at ea and ea+2 (the range is reversed when lo > hi, and a value equal
 * to either bound is inside). Same rule as the verified 0x0BD8CE draft. */
static int cmp2_w_out(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);
    int16_t s = (int16_t)v;

    return (lo <= hi) ? !(s >= lo && s <= hi) : !(s > hi || s < lo);
}

int Ea_14F440(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a1 = r->a[1];

    r->a[7] = sp0 - 12u;                                 /* 0x14F440 movem.l d1-d2/a1 */
    wr32(m, r->a[7] + 0u, d1);
    wr32(m, r->a[7] + 4u, d2);
    wr32(m, r->a[7] + 8u, a1);

    d0 = set_word(d0, rd16(m, r->a[7] + 0x12u));          /* 0x14F444 word SP+6 */
    a1 = rd32(m, r->a[7] + 0x14u);                        /* 0x14F448 long SP+8 */
    d2 = set_word(d2, rd16(m, a1 + 0x66u));               /* 0x14F44C */
    if ((int16_t)(uint16_t)d0 < (int16_t)(uint16_t)d2)    /* 0x14F450 blt */
        goto miss;

    d1 = set_word(d1, (uint16_t)d0);                      /* 0x14F456 move.w d0,d1 */
    d0 = set_word(d0, rd16(m, r->a[7] + 0x10u));          /* 0x14F458 word SP+4 */
    push_long(m, r, 0x14F462u);                           /* 0x14F45C jsr $bd8ce.l */
    Ea_0BD8CE(m, r);
    d0 = r->d[0];
    if ((int16_t)(uint16_t)d2 < (int16_t)(uint16_t)d0)    /* 0x14F462 blt */
        goto miss;

    /* 0x14F468: how far the probe sits below the box baseline */
    d0 = set_word(d0, rd16(m, a1 + 0xBAu));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 8u));      /* 0x14F46C addq.w #8 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, r->a[7] + 0x10u))); /* 0x14F46E */
    d1 = set_word(d1, (uint16_t)d0);                      /* 0x14F472 move.w d0,d1 */
    if ((uint16_t)d1 == 0u)                              /* 0x14F474 bne */
        d0 = set_word(d0, 1u);                           /* 0x14F478 move.w #1,d0 */

    if (cmp2_w_out(m, r->a[7] + 0x18u, (uint16_t)d1))     /* 0x14F47C/0x14F482 bcs */
        goto miss;

    d1 = rd32(m, r->a[7] + 0u);                          /* 0x14F486 movem.l (a7)+ */
    d2 = rd32(m, r->a[7] + 4u);
    a1 = rd32(m, r->a[7] + 8u);
    r->a[7] = sp0 + 4u;                                  /* 0x14F48A rts */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[1] = a1;
    return 0;

miss:
    d0 = 0u;                                             /* 0x14F48C moveq #0,d0 */
    d1 = rd32(m, r->a[7] + 0u);                          /* 0x14F48E movem.l (a7)+ */
    d2 = rd32(m, r->a[7] + 4u);
    a1 = rd32(m, r->a[7] + 8u);
    r->a[7] = sp0 + 4u;                                  /* 0x14F492 rts */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[1] = a1;
    return 0;
}
