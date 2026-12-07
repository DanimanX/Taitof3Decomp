/* ROM 0x133908: reset every text/playfield window of the stage-3 "how to
 * play" screen. Seven TRAP #8 task-hold requests (masks 8, 0x10, 0x20, 0x40,
 * 0x80, 0x100, 0x400) synchronise the kernel tasks, the eight word slots at
 * A5-0x7F12..A5-0x7EF6 are cleared and then fifty-one blocks fill one tile
 * rectangle each with a constant word. The word at A5-0x7EC2 (0x40013E)
 * selects which half of the block sequence runs (0x133976.. for the normal
 * layout, 0x133C1E.. for the mirrored one) and, inside every block, whether
 * A0 walks up from the first address or down from the second.
 *
 * Verified bit-exact against a within-frame segment capture
 * 0x133908..0x1343D6: the capture ends at the TRAP #5 suspension, so the
 * stage-dependent text draws at 0x1343D8..0x134458 (three jsr 0x132902 calls)
 * are not part of this translation.
 *
 *   133908  move.l #8,-(SP) / trap #8 / addq.l #4,SP   (x7)
 *   13394E  clr.w A5-0x7F12 .. A5-0x7EF6               (x8)
 *   13396E  tst.w A5-0x7EC2 / bne -> 0x133C1E
 *   133C1A  bra.w 0x133EF6 / 0x133EF6 blocks 27..50 / 0x1343D6 trap #5
 */
#include "ea_auto.h"

/* Kernel TRAP #8 handler 0x001606 ("hold": wait for the tasks in MASK): with
 * D2 = current task id (word at A5-0x7D0E, 0x4002F2) it clears the caller's
 * own bit from the mask and, for every remaining set bit n, ORs
 * 0x40000000|(1<<id) into the long at 0x400300+4n (the task status, which
 * keeps only its bit 0x20000000 when 0x40000000 is clear) and bit id into the
 * word at 0x400380+2n (the pending mask). */
static void s_001606(const f3mem_t *m, uint32_t mask)
{
    uint32_t a3 = 0x400380u, a4 = 0x400300u, d0, d1, d2;
    uint16_t id = rd16(m, 0x4002F2u);

    if (id > 15u)
        return;                                 /* 0x001612 cmpi.w #$F */
    d0 = mask;
    d0 = (d0 & ~0x1u) | 0u;                     /* 0x00161E bclr.b id,D0 (id = 0) */
    d1 = 0x40000001u;                           /* 0x001620/0x001622/0x001624 */
    for (;;) {
        int carry = (d0 & 0x1u) != 0u;          /* 0x001630 lsr.l #1,D0 */

        d0 >>= 1;
        if (carry) {                            /* 0x001632 bcs */
            d2 = rd32(m, a4);                   /* 0x001638 */
            if ((d2 & 0x40000000u) == 0u)       /* 0x00163A btst.b #$1E */
                d2 &= 0x20000000u;              /* 0x001640 andi.l */
            d2 |= d1;                           /* 0x001646 or.l */
            wr32(m, a4, d2);                    /* 0x001648 */
            d2 = rd16(m, a3);                   /* 0x00164A */
            wr16(m, a3, (uint16_t)(d2 | (d1 & 0xFFFFu)));  /* 0x00164C/0x00164E */
        } else if (d0 == 0u) {
            break;                              /* 0x001634 beq */
        }
        a3 += 2u;                               /* 0x001650 */
        a4 += 4u;                               /* 0x001652 */
    }
}

/* 0x13398C move.w D1,(A0)+ / dbra D0 (ascending) or 0x1339B8 move.w D1,-(A0)
 * / dbra D0 (descending): D0+1 words of V. Returns the A0 the dbf loop
 * leaves. */
static uint32_t s_fill(const f3mem_t *m, uint32_t up, uint32_t down, uint16_t n, uint16_t v, int desc)
{
    uint32_t i;

    if (!desc)
        for (i = 0; i <= (uint32_t)n; i++)
            wr16(m, up + 2u * i, v);
    else
        for (i = 0; i <= (uint32_t)n; i++)
            wr16(m, down - 2u * i, v);
    return desc ? down - 2u * ((uint32_t)n + 1u) : up + 2u * ((uint32_t)n + 1u);
}

typedef struct {
    uint32_t up, down;
    uint16_t n, v;
} fill_t;

static const fill_t s_fills[51] = {
    /* 00: 0x133976 */ { 0x624430u, 0x624440u, 0x001Fu, 0x0000u },
    /* 01: 0x1339AA */ { 0x624470u, 0x624574u, 0x0099u, 0x8000u },
    /* 02: 0x1339DE */ { 0x6245A4u, 0x624594u, 0x000Fu, 0x0000u },
    /* 03: 0x133A12 */ { 0x6245C4u, 0x6245C0u, 0x0015u, 0x8000u },
    /* 04: 0x133A46 */ { 0x6245F0u, 0x6245D0u, 0x0007u, 0x0000u },
    /* 05: 0x133A7A */ { 0x625030u, 0x625040u, 0x001Fu, 0x0000u },
    /* 06: 0x133AAE */ { 0x625070u, 0x62515Cu, 0x008Du, 0xF942u },
    /* 07: 0x133AE2 */ { 0x62518Cu, 0x6251D0u, 0x0039u, 0x0000u },
    /* 08: 0x133B16 */ { 0x625230u, 0x625240u, 0x001Fu, 0x0000u },
    /* 09: 0x133B4A */ { 0x625270u, 0x625374u, 0x0099u, 0x6639u },
    /* 10: 0x133B7E */ { 0x6253A4u, 0x625394u, 0x000Fu, 0x0000u },
    /* 11: 0x133BB2 */ { 0x6253C4u, 0x6253C0u, 0x0015u, 0x6639u },
    /* 12: 0x133BE6 */ { 0x6253F0u, 0x6253D0u, 0x0007u, 0x0000u },
    /* 13: 0x133C1E */ { 0x624430u, 0x624440u, 0x001Fu, 0x0000u },
    /* 14: 0x133C52 */ { 0x624470u, 0x62455Cu, 0x008Du, 0xA000u },
    /* 15: 0x133C86 */ { 0x62458Cu, 0x624574u, 0x000Bu, 0x8000u },
    /* 16: 0x133CBA */ { 0x6245A4u, 0x624594u, 0x000Fu, 0x0000u },
    /* 17: 0x133CEE */ { 0x6245C4u, 0x6245C0u, 0x0015u, 0x8000u },
    /* 18: 0x133D22 */ { 0x6245F0u, 0x6245D0u, 0x0007u, 0x0000u },
    /* 19: 0x133D56 */ { 0x625030u, 0x625040u, 0x001Fu, 0x0000u },
    /* 20: 0x133D8A */ { 0x625070u, 0x62515Cu, 0x008Du, 0x5DA6u },
    /* 21: 0x133DBE */ { 0x62518Cu, 0x6251D0u, 0x0039u, 0x0000u },
    /* 22: 0x133DF2 */ { 0x625230u, 0x625240u, 0x001Fu, 0x0000u },
    /* 23: 0x133E26 */ { 0x625270u, 0x625374u, 0x0099u, 0x6639u },
    /* 24: 0x133E5A */ { 0x6253A4u, 0x625394u, 0x000Fu, 0x0000u },
    /* 25: 0x133E8E */ { 0x6253C4u, 0x6253C0u, 0x0015u, 0x6639u },
    /* 26: 0x133EC2 */ { 0x6253F0u, 0x6253D0u, 0x0007u, 0x0000u },
    /* 27: 0x133EF6 */ { 0x627230u, 0x627240u, 0x0000u, 0x300Fu },
    /* 28: 0x133F2A */ { 0x627270u, 0x627374u, 0x0000u, 0x300Fu },
    /* 29: 0x133F5E */ { 0x6273A4u, 0x627394u, 0x0000u, 0x300Fu },
    /* 30: 0x133F92 */ { 0x6273C4u, 0x6273D0u, 0x0000u, 0x300Fu },
    /* 31: 0x133FC6 */ { 0x627430u, 0x627440u, 0x0000u, 0x0100u },
    /* 32: 0x133FFA */ { 0x627470u, 0x627574u, 0x0000u, 0x0120u },
    /* 33: 0x13402E */ { 0x6275A4u, 0x627594u, 0x0000u, 0x0100u },
    /* 34: 0x134062 */ { 0x6275C4u, 0x6275D0u, 0x0000u, 0x0120u },
    /* 35: 0x134096 */ { 0x627630u, 0x627640u, 0x0000u, 0xE216u },
    /* 36: 0x1340CA */ { 0x627670u, 0x627774u, 0x0000u, 0xEA16u },
    /* 37: 0x1340FE */ { 0x6277A4u, 0x627794u, 0x0000u, 0xEA16u },
    /* 38: 0x134132 */ { 0x6277C4u, 0x6277D0u, 0x0000u, 0xEA16u },
    /* 39: 0x134166 */ { 0x62B030u, 0x62B1D0u, 0x0000u, 0x1002u },
    /* 40: 0x13419A */ { 0x62B230u, 0x62B3D0u, 0x0000u, 0x1004u },
    /* 41: 0x1341CE */ { 0x62B430u, 0x62B5D0u, 0x0000u, 0x1108u },
    /* 42: 0x134202 */ { 0x62B630u, 0x62B7D0u, 0x0000u, 0x100Cu },
    /* 43: 0x134236 */ { 0x620432u, 0x6205CEu, 0x00E6u, 0x1800u },
    /* 44: 0x13426A */ { 0x620632u, 0x62063Eu, 0x001Eu, 0x1C00u },
    /* 45: 0x13429E */ { 0x620672u, 0x620772u, 0x0098u, 0x1C00u },
    /* 46: 0x1342D2 */ { 0x6207A6u, 0x620792u, 0x000Eu, 0x1C00u },
    /* 47: 0x134306 */ { 0x6207C6u, 0x6207CEu, 0x001Cu, 0x1C00u },
    /* 48: 0x13433A */ { 0x620832u, 0x6209CEu, 0x00E6u, 0x2000u },
    /* 49: 0x13436E */ { 0x620C32u, 0x620DCEu, 0x00E6u, 0x2800u },
    /* 50: 0x1343A2 */ { 0x620E32u, 0x620FCEu, 0x00E6u, 0x2C00u },
};

int Ea_133908(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    int desc, k;

    /* 0x133908..0x13394C: move.l #mask,-(SP) / trap #8 / addq.l #4,SP (x7) */
    push_long(m, r, 0x00000008u);  s_001606(m, 0x00000008u);  r->a[7] += 4u;
    push_long(m, r, 0x00000010u);  s_001606(m, 0x00000010u);  r->a[7] += 4u;
    push_long(m, r, 0x00000020u);  s_001606(m, 0x00000020u);  r->a[7] += 4u;
    push_long(m, r, 0x00000040u);  s_001606(m, 0x00000040u);  r->a[7] += 4u;
    push_long(m, r, 0x00000080u);  s_001606(m, 0x00000080u);  r->a[7] += 4u;
    push_long(m, r, 0x00000100u);  s_001606(m, 0x00000100u);  r->a[7] += 4u;
    push_long(m, r, 0x00000400u);  s_001606(m, 0x00000400u);  r->a[7] += 4u;

    /* 0x13394E..0x13396A: clr.w on the eight word slots */
    wr16(m, a5 - 0x7F12u, 0x0000u);
    wr16(m, a5 - 0x7F0Eu, 0x0000u);
    wr16(m, a5 - 0x7F0Au, 0x0000u);
    wr16(m, a5 - 0x7F06u, 0x0000u);
    wr16(m, a5 - 0x7F02u, 0x0000u);
    wr16(m, a5 - 0x7EFEu, 0x0000u);
    wr16(m, a5 - 0x7EFAu, 0x0000u);
    wr16(m, a5 - 0x7EF6u, 0x0000u);

    /* 0x13396E tst.w A5-0x7EC2 ; bne.w 0x133C1E: the mirrored layout runs
     * blocks 13..26 (and their per-block test then picks the descending
     * halves); the normal layout runs blocks 0..12. */
    desc = rd16(m, 0x40013Eu) != 0u;
    if (!desc)
        for (k = 0; k < 13; k++) {
            a0 = s_fill(m, s_fills[k].up, s_fills[k].down, s_fills[k].n, s_fills[k].v, 0);
            d0 = (d0 & 0xFFFF0000u) | 0xFFFFu;
            d1 = (d1 & 0xFFFF0000u) | s_fills[k].v;
        }
    else
        for (k = 13; k < 27; k++) {
            a0 = s_fill(m, s_fills[k].up, s_fills[k].down, s_fills[k].n, s_fills[k].v, 1);
            d0 = (d0 & 0xFFFF0000u) | 0xFFFFu;
            d1 = (d1 & 0xFFFF0000u) | s_fills[k].v;
        }

    /* 0x133EF6 .. 0x1343A2: blocks 27..50, every one with its own
     * tst.w A5-0x7EC2 test */
    for (k = 27; k < 51; k++) {
        a0 = s_fill(m, s_fills[k].up, s_fills[k].down, s_fills[k].n, s_fills[k].v, desc);
        d0 = (d0 & 0xFFFF0000u) | 0xFFFFu;
        d1 = (d1 & 0xFFFF0000u) | s_fills[k].v;
    }

    r->a[0] = a0;
    r->d[0] = d0;
    r->d[1] = d1;
    r->pc = 0x001343D6u;                   /* 0x1343D6 trap #5: suspends here, */
    return 0;                              /* the return address still stacked */
}
