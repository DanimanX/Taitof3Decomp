/* ROM 0x0A67CC: hit test of the point (D0.w, D1.w) against the two collision
 * boxes of the slot at A0 -- x bounds at +0/+2 and y at +4/+6 for the first
 * box, +8/+A and +C/+E for the second -- and, on a hit, set the slot's +0x10
 * flag byte, copy the slot's +0x12 byte to A2+0x1C and leave D2.w = -1.
 * Outside both boxes D2.w = 0 and nothing is written:
 *
 *   0A67CC  clr.w d2
 *   0A67CE  cmp2.w (a0),d0      ; bcs -> second box (bounds +0/+2)
 *   0A67D4  cmp2.w $4(a0),d1    ; bcs -> second box (bounds +4/+6)
 *   0A67DC  bset.b #2,$10(a0) ; bclr.b #0,$10(a0) ; bclr.b #1,$10(a0)
 *   0A67EE  tst.w d4 ; beq -> 0A67F8 ; bset.b #3,$10(a0)
 *   0A67F8  move.b $12(a0),$1c(a2) ; move.w #$ffff,d2
 *   0A6802  tst.b $1(a2) ; beq -> rts ; bset.b #1,$10(a0)
 *   0A680E  rts
 *   0A6810  the same against the second box, except it SETS bit 0 (+8/+A,
 *           +C/+E) instead of clearing it (and still clears bit 1)
 *   0A6852  rts
 *
 * cmp2.w <ea>,Dn is a signed range test: the carry is clear while
 * lo <= Dn <= hi (both bounds inclusive) and set outside, so `bcs` after each
 * test means "outside this box". Called from 0x0A6746 / 0x0A6776, which walk
 * the 0x60 slots at A5-0x1568: D0/D1 are the x/y point, D4 a flag and A2 the
 * other object. */
#include "ea_auto.h"

/* cmp2.w <lo.w,hi.w>,v : nonzero when v is outside the signed bounds. */
static int outside(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    const int16_t lo = (int16_t)rd16(m, addr);
    const int16_t hi = (int16_t)rd16(m, addr + 2u);
    return (int16_t)v < lo || (int16_t)v > hi;
}

int Ea_0A67CC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a0 = r->a[0];
    const uint32_t a2 = r->a[2];
    const uint16_t d0 = (uint16_t)r->d[0];
    const uint16_t d1 = (uint16_t)r->d[1];
    uint32_t d2 = r->d[2] & 0xFFFF0000u;         /* 0x0A67CC clr.w d2 */

    if (!outside(m, a0 + 0x0u, d0) &&            /* 0x0A67CE cmp2.w (a0),d0 */
        !outside(m, a0 + 0x4u, d1)) {            /* 0x0A67D4 cmp2.w $4(a0),d1 */
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x04u)); /* 0x0A67DC bset.b #2 */
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) & ~0x01u)); /* 0x0A67E2 bclr.b #0 */
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) & ~0x02u)); /* 0x0A67E8 bclr.b #1 */
        if ((uint16_t)r->d[4] != 0u)             /* 0x0A67EE tst.w d4 ; beq */
            wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x08u)); /* 0x0A67F2 bset.b #3 */
        wr8(m, a2 + 0x1Cu, rd8(m, a0 + 0x12u));  /* 0x0A67F8 */
        d2 |= 0xFFFFu;                           /* 0x0A67FE move.w #$ffff,d2 */
        if (rd8(m, a2 + 0x01u) != 0u)            /* 0x0A6802 tst.b $1(a2) ; beq */
            wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x02u)); /* 0x0A6808 bset.b #1 */
        r->d[2] = d2;
        r->a[7] += 4u;                           /* 0x0A680E rts */
        return 0;
    }

    /* 0x0A6810: the second box, x at +8/+A and y at +C/+E. */
    if (!outside(m, a0 + 0x8u, d0) &&            /* 0x0A6810 cmp2.w $8(a0),d0 */
        !outside(m, a0 + 0xCu, d1)) {            /* 0x0A6818 cmp2.w $c(a0),d1 */
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x04u)); /* 0x0A6820 bset.b #2 */
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x01u)); /* 0x0A6826 bset.b #0 */
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) & ~0x02u)); /* 0x0A682C bclr.b #1 */
        if ((uint16_t)r->d[4] != 0u)             /* 0x0A6832 tst.w d4 ; beq */
            wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x08u)); /* 0x0A6836 bset.b #3 */
        wr8(m, a2 + 0x1Cu, rd8(m, a0 + 0x12u));  /* 0x0A683C */
        d2 |= 0xFFFFu;                           /* 0x0A6842 move.w #$ffff,d2 */
        if (rd8(m, a2 + 0x01u) != 0u)            /* 0x0A6846 tst.b $1(a2) ; beq */
            wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x02u)); /* 0x0A684C bset.b #1 */
    }

    r->d[2] = d2;
    r->a[7] += 4u;                               /* 0x0A6852 rts */
    return 0;
}
