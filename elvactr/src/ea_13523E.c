/* ROM 0x13523E: recompute the A5+0x36E0-relative scroll window for the level
 * selected by A5-0x6104 & 7. The level picks a base record (long table
 * 0x136354) whose +6/+8 words are the window size, and an 8-byte entry of
 * 0x134F86 whose +4/+6 words are the window origin; the difference plus 0xE on
 * Y is scaled by 16, clamped to X 0x408..0x9B8 / Y 0x45C..0x8B4, stored as the
 * 24.8 fixed-point window at A5+0x36F8/A5+0x36FC, and the centred offsets are
 * added to the running A5+0x36E0/A5+0x36E4 base to give A5+0x36F0/A5+0x36F4
 * (half offsets at A5+0x36E8/A5+0x36EC). Every register is saved. */
#include "ea_auto.h"

int Ea_13523E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t d0, d1, d2, w1, w2;
    uint32_t a0, t, v1, v2, d3, d4;

    /* 0x13523E movem.l d0-d7/a0-a4,-(a7) (restored by the closing movem) */
    d0 = (uint16_t)(rd16(m, a5 - 0x6104u) & 0x0007u); /* 0x135242/0x135246 */
    a0 = rd32(m, 0x136354u + (uint32_t)d0 * 4u);      /* 0x13524A..0x13524E */
    d1 = rd16(m, a0 + 6u);                            /* 0x135252 */
    d2 = rd16(m, a0 + 8u);                            /* 0x135256 */
    t = 0x134F86u + (uint32_t)d0 * 8u;                /* 0x13525A/0x13525E */

    /* 0x135262..0x135270 */
    d1 = (uint16_t)(d1 - rd16(m, t + 4u));
    d2 = (uint16_t)(d2 - rd16(m, t + 6u));
    d2 = (uint16_t)(d2 + 0x000Eu);
    d1 = (uint16_t)(d1 << 4);
    d2 = (uint16_t)(d2 << 4);

    /* 0x135272..0x1352A0: unsigned clamps (bcc = >= skips, bls = <= skips) */
    if (d1 < 0x0408u) d1 = 0x0408u;
    if (d1 > 0x09B8u) d1 = 0x09B8u;
    if (d2 < 0x045Cu) d2 = 0x045Cu;
    if (d2 > 0x08B4u) d2 = 0x08B4u;

    /* 0x1352A2 movem.l d1-d2,-(a7) saves the longs only so that 0x1352BA can
     * undo the scaling below; the values used afterwards are the words, and
     * this routine's own opening movem restores D1/D2 at the end anyway.
     * 0x1352A6..0x1352B6 ext.l/lsl.l #4/lsl.l #8 = <<12 into the 24.8 window. */
    wr32(m, a5 + 0x36F8u, (uint32_t)((int32_t)(int16_t)d1 << 12));
    wr32(m, a5 + 0x36FCu, (uint32_t)((int32_t)(int16_t)d2 << 12));

    /* 0x1352BE..0x1352D0 subi.w #$6e0 / #$688 ; swap ; clr.w ; asr.l #4 */
    w1 = (uint16_t)(d1 - 0x06E0u);
    w2 = (uint16_t)(d2 - 0x0688u);
    v1 = (uint32_t)(((int32_t)((uint32_t)w1 << 16)) >> 4);
    v2 = (uint32_t)(((int32_t)((uint32_t)w2 << 16)) >> 4);

    /* 0x1352D2..0x1352E2 */
    d3 = rd32(m, a5 + 0x36E0u) + v1;
    d4 = rd32(m, a5 + 0x36E4u) + v2;
    wr32(m, a5 + 0x36F0u, d3);
    wr32(m, a5 + 0x36F4u, d4);

    /* 0x1352E6..0x1352EE asr.l #4 again, then the half-offsets */
    v1 = (uint32_t)(((int32_t)v1) >> 4);
    v2 = (uint32_t)(((int32_t)v2) >> 4);
    wr32(m, a5 + 0x36E8u, v1);
    wr32(m, a5 + 0x36ECu, v2);

    r->a[7] = sp + 4u;                               /* 0x1352F2 movem.l (a7)+ ; rts */
    return 0;
}
