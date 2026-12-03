/* ROM 0x0CF3BE: activate boss sub-part flags, set script 0x0CDF04 and sprite 0xAC, and snap to parent + offset. */
#include "bb_auto.h"

int Bb_0CF3BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0 = r->a[0];
    uint16_t d0;

    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u)); /* 0x0CF3BE bset #6,$2(a6) */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x80u)); /* 0x0CF3C4 bset #7,$1(a6) */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~4u));   /* 0x0CF3CA bclr #2,$2(a6) */
    wr8(m, a6, (uint8_t)(rd8(m, a6) & ~4u));             /* 0x0CF3D0 bclr #2,(a6) */
    wr32(m, a6 + 0x26u, 0x000CDF04u);                    /* 0x0CF3D4 */
    wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u));            /* 0x0CF3DC */
    wr16(m, a6 + 0x2Eu, 0u);                             /* 0x0CF3E2 */
    wr32(m, a6 + 0x66u, rd32(m, a6 + 0x26u));            /* 0x0CF3E6 */
    wr8(m, a6 + 0x0Eu, 0xACu);                           /* 0x0CF3EC */

    d0 = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u)); /* 0x0CF3F2-0x0CF3F6 */
    wr16(m, a6 + 6u, d0);                                /* 0x0CF3FA */
    d0 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u)); /* 0x0CF3FE-0x0CF402 */
    wr16(m, a6 + 0x0Au, d0);                             /* 0x0CF406 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    wr8(m, a6 + 0x6Bu, 0u);                              /* 0x0CF40A */
    r->a[7] += 4u;                                       /* 0x0CF40E rts */
    return 0;
}
