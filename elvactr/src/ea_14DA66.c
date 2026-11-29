/* ROM 0x14DA66: clear and reset the stage-6 display: fills 14 pairs of gfx
 * RAM blocks (0x62xxxx text/layer RAM and 0x62Bxxx pivot RAM) with fixed tile
 * words, then seeds the 0x40B732..0x40B764 work-RAM block with the new stage's
 * scroll/tile settings, yields to the next frame and uploads two layer maps.
 *
 * The capture covers the entry segment only: the harness dumps the "post" at
 * the first `trap #5` (0x14DD96), i.e. every block above plus the twelve word
 * stores, so this translation stops there. The tail (two `trap #5` yields and
 * two Ea_006814 uploads) is a separate, already verified call.
 *
 * Every block is the same shape (interlace flag -(0x7EC2)(A5) picks the arm):
 *      tst.w -$7ec2(a5) ; bne <down arm>
 *      lea.l <base>.l,a0 ; move.w #<n>,d0 ; move.w #<val>,d1
 *      move.w d1,(a0)+   (or -(a0) in the down arm) ; dbra d0
 * i.e. n+1 words from <base> upwards, or n+1 words below <base> downwards. */
#include "ea_auto.h"

/* 0x14DA80 / 0x14DA98: n+1 words at a, a+2, ... ; returns the final A0 */
static uint32_t fill_up(const f3mem_t *m, uint32_t a, uint16_t n, uint16_t v)
{
    uint32_t i;
    for (i = 0; i <= n; i++, a += 2u)
        wr16(m, a, v);
    return a;
}

/* 0x14DA98 / 0x14DAD8: n+1 words below a, downwards; returns the final A0 */
static uint32_t fill_down(const f3mem_t *m, uint32_t a, uint16_t n, uint16_t v)
{
    uint32_t i;
    for (i = 0; i <= n; i++) {
        a -= 2u;
        wr16(m, a, v);
    }
    return a;
}

int Ea_14DA66(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint16_t d0w = (uint16_t)r->d[0], d1w = (uint16_t)r->d[1], d2w = (uint16_t)r->d[2];
    int flag;

    /* 0x14DA66 movem.l d0-d7/a0-a4,-(a7) */
    r->a[7] = sp - 52u;
    wr32(m, r->a[7] + 0u, r->d[0]);  wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);  wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]); wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->d[6]); wr32(m, r->a[7] + 28u, r->d[7]);
    wr32(m, r->a[7] + 32u, r->a[0]); wr32(m, r->a[7] + 36u, r->a[1]);
    wr32(m, r->a[7] + 40u, r->a[2]); wr32(m, r->a[7] + 44u, r->a[3]);
    wr32(m, r->a[7] + 48u, r->a[4]);

    flag = rd16(m, a5 - 0x7EC2u) != 0;                 /* 0x14DA6A tst.w -$7ec2(a5) */

    /* 0x14DA72: flag 0 fills up from 0x624470, flag != 0 fills down from 0x6245A6 */
    if (flag) { a0 = fill_down(m, 0x6245A6u, 0x00B2u, 0x2000u); d1w = 0x2000u; }
    else      { a0 = fill_up(m, 0x624470u, 0x00B2u, 0x2000u); d1w = 0x2000u; }
    d0w = 0xFFFFu;                                 /* 0x14DA82/0x14DA9A dbra expires */

    /* 0x14DA9E: D2 = 0x603C, or 0x633F when interlaced (the 0x625xxx block's word) */
    d2w = 0x603Cu;
    if (flag)
        d2w = 0x633Fu;

    /* 0x14DAB6: flag 0 fills up from 0x625070, flag != 0 fills down from 0x6251A6 */
    if (flag) { a0 = fill_down(m, 0x6251A6u, 0x00B2u, d2w); d1w = d2w; }
    else      { a0 = fill_up(m, 0x625070u, 0x00B2u, d2w); d1w = d2w; }
    d0w = 0xFFFFu;                                 /* 0x14DAC4/0x14DADA dbra expires */
    /* 0x14DAE6: flag 0 fills up from 0x626030, flag != 0 fills down from 0x6261D0 */
    if (flag) { a0 = fill_down(m, 0x6261D0u, 0x0000u, 0x00AAu); d1w = 0x00AAu; }
    else      { a0 = fill_up(m, 0x626030u, 0x0000u, 0x00AAu); d1w = 0x00AAu; }
    d0w = 0xFFFFu;                                 /* 0x14DAF6/0x14DB0E dbra expires */
    /* 0x14DB1A: flag 0 fills up from 0x626230, flag != 0 fills down from 0x6263D0 */
    if (flag) { a0 = fill_down(m, 0x6263D0u, 0x0000u, 0x77FFu); d1w = 0x77FFu; }
    else      { a0 = fill_up(m, 0x626230u, 0x0000u, 0x77FFu); d1w = 0x77FFu; }
    d0w = 0xFFFFu;                                 /* 0x14DB2A/0x14DB42 dbra expires */
    /* 0x14DB4E: flag 0 fills up from 0x6272D0, flag != 0 fills down from 0x6272B0 */
    if (flag) { a0 = fill_down(m, 0x6272B0u, 0x0000u, 0x700Fu); d1w = 0x700Fu; }
    else      { a0 = fill_up(m, 0x6272D0u, 0x0000u, 0x700Fu); d1w = 0x700Fu; }
    d0w = 0xFFFFu;                                 /* 0x14DB5E/0x14DB76 dbra expires */
    /* 0x14DB82: flag 0 fills up from 0x62B030, flag != 0 fills down from 0x62B1D0 */
    if (flag) { a0 = fill_down(m, 0x62B1D0u, 0x0000u, 0xB002u); d1w = 0xB002u; }
    else      { a0 = fill_up(m, 0x62B030u, 0x0000u, 0xB002u); d1w = 0xB002u; }
    d0w = 0xFFFFu;                                 /* 0x14DB92/0x14DBAA dbra expires */
    /* 0x14DBB6: flag 0 fills up from 0x62B230, flag != 0 fills down from 0x62B3D0 */
    if (flag) { a0 = fill_down(m, 0x62B3D0u, 0x0000u, 0xB004u); d1w = 0xB004u; }
    else      { a0 = fill_up(m, 0x62B230u, 0x0000u, 0xB004u); d1w = 0xB004u; }
    d0w = 0xFFFFu;                                 /* 0x14DBC6/0x14DBDE dbra expires */
    /* 0x14DBEA: flag 0 fills up from 0x62B430, flag != 0 fills down from 0x62B5D0 */
    if (flag) { a0 = fill_down(m, 0x62B5D0u, 0x0000u, 0xB008u); d1w = 0xB008u; }
    else      { a0 = fill_up(m, 0x62B430u, 0x0000u, 0xB008u); d1w = 0xB008u; }
    d0w = 0xFFFFu;                                 /* 0x14DBFA/0x14DC12 dbra expires */
    /* 0x14DC1E: flag 0 fills up from 0x62B630, flag != 0 fills down from 0x62B7D0 */
    if (flag) { a0 = fill_down(m, 0x62B7D0u, 0x0000u, 0xB11Cu); d1w = 0xB11Cu; }
    else      { a0 = fill_up(m, 0x62B630u, 0x0000u, 0xB11Cu); d1w = 0xB11Cu; }
    d0w = 0xFFFFu;                                 /* 0x14DC2E/0x14DC46 dbra expires */
    /* 0x14DC52: flag 0 fills up from 0x620432, flag != 0 fills down from 0x6205CE */
    if (flag) { a0 = fill_down(m, 0x6205CEu, 0x00E6u, 0x1800u); d1w = 0x1800u; }
    else      { a0 = fill_up(m, 0x620432u, 0x00E6u, 0x1800u); d1w = 0x1800u; }
    d0w = 0xFFFFu;                                 /* 0x14DC62/0x14DC7A dbra expires */
    /* 0x14DC86: flag 0 fills up from 0x620632, flag != 0 fills down from 0x62069E */
    if (flag) { a0 = fill_down(m, 0x62069Eu, 0x004Eu, 0x1C00u); d1w = 0x1C00u; }
    else      { a0 = fill_up(m, 0x620632u, 0x004Eu, 0x1C00u); d1w = 0x1C00u; }
    d0w = 0xFFFFu;                                 /* 0x14DC96/0x14DCAE dbra expires */
    /* 0x14DCBA: flag 0 fills up from 0x6206D2, flag != 0 fills down from 0x6206AE */
    if (flag) { a0 = fill_down(m, 0x6206AEu, 0x0006u, 0x1C00u); d1w = 0x1C00u; }
    else      { a0 = fill_up(m, 0x6206D2u, 0x0006u, 0x1C00u); d1w = 0x1C00u; }
    d0w = 0xFFFFu;                                 /* 0x14DCCA/0x14DCE2 dbra expires */
    /* 0x14DCEE: flag 0 fills up from 0x6206E2, flag != 0 fills down from 0x6207CE */
    if (flag) { a0 = fill_down(m, 0x6207CEu, 0x008Eu, 0x1C00u); d1w = 0x1C00u; }
    else      { a0 = fill_up(m, 0x6206E2u, 0x008Eu, 0x1C00u); d1w = 0x1C00u; }
    d0w = 0xFFFFu;                                 /* 0x14DCFE/0x14DD16 dbra expires */
    /* 0x14DD22: flag 0 fills up from 0x620E32, flag != 0 fills down from 0x620FCE */
    if (flag) { a0 = fill_down(m, 0x620FCEu, 0x00E6u, 0x2C00u); d1w = 0x2C00u; }
    else      { a0 = fill_up(m, 0x620E32u, 0x00E6u, 0x2C00u); d1w = 0x2C00u; }
    d0w = 0xFFFFu;                                 /* 0x14DD32/0x14DD4A dbra expires */

    /* 0x14DD4E: stage-6 scroll/tile settings at A5+0x3732..0x3764 */
    wr16(m, a5 + 0x3732u, 0x0000u);
    wr16(m, a5 + 0x3750u, 0x0000u);
    wr16(m, a5 + 0x3752u, 0x0000u);
    wr16(m, a5 + 0x3754u, 0x0001u);
    wr16(m, a5 + 0x3756u, 0x0000u);
    wr16(m, a5 + 0x3758u, 0x0000u);
    wr16(m, a5 + 0x375Au, 0x0005u);
    wr16(m, a5 + 0x375Cu, 0x0000u);
    wr16(m, a5 + 0x375Eu, 0x0000u);
    wr16(m, a5 + 0x3760u, 0x0009u);
    wr16(m, a5 + 0x3762u, 0x0000u);
    wr16(m, a5 + 0x3764u, 0x0000u);

    /* 0x14DD96 `trap #5`: the captured post state (nothing left pushed, one
     * yield still ahead of the two uploads). */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
    r->a[0] = a0;
    return 0;
}
