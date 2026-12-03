/* ROM 0x0CF778: set boss sub-part script 0x0CDEA0 and sprite 0xAC, clear bit 2 of (A6) and +0x6B, snap to parent. */
#include "bb_auto.h"

int Bb_0CF778(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0 = r->a[0];
    uint16_t d0;

    wr8(m, a6, (uint8_t)(rd8(m, a6) & ~4u));             /* 0x0CF778 bclr #2,(a6) */
    wr32(m, a6 + 0x26u, 0x000CDEA0u);                    /* 0x0CF77C */
    wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u));            /* 0x0CF784 */
    wr16(m, a6 + 0x2Eu, 0u);                             /* 0x0CF78A */
    wr32(m, a6 + 0x66u, rd32(m, a6 + 0x26u));            /* 0x0CF78E */
    wr8(m, a6 + 0x0Eu, 0xACu);                           /* 0x0CF794 */

    d0 = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u)); /* 0x0CF79A-0x0CF79E */
    wr16(m, a6 + 6u, d0);                                /* 0x0CF7A2 */
    d0 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u)); /* 0x0CF7A6-0x0CF7AA */
    wr16(m, a6 + 0x0Au, d0);                             /* 0x0CF7AE */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    wr8(m, a6 + 0x6Bu, 0u);                              /* 0x0CF7B2 */
    r->a[7] += 4u;                                       /* 0x0CF7B6 rts */
    return 0;
}
