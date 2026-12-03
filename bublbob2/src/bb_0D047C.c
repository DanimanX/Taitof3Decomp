/* ROM 0x0D047C: clear flag bit 2 and phase +0x6B, set script 0x0CDEF0 and priority 0xAC, follow A0. */
#include "bb_auto.h"

int Bb_0D047C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0 = r->a[0];
    uint16_t d0;

    wr8(m, a6, (uint8_t)(rd8(m, a6) & ~0x04u));                   /* 0x0D047C bclr #2, (a6) */
    wr32(m, a6 + 0x26u, 0x000CDEF0u);                             /* 0x0D0480 */
    wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u));                     /* 0x0D0488 */
    wr16(m, a6 + 0x2Eu, 0u);                                      /* 0x0D048E */
    wr32(m, a6 + 0x66u, rd32(m, a6 + 0x26u));                     /* 0x0D0492 */
    wr8(m, a6 + 0x0Eu, 0xACu);                                    /* 0x0D0498 */
    d0 = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u));     /* 0x0D049E-0x0D04A2 */
    wr16(m, a6 + 6u, d0);                                         /* 0x0D04A6 */
    d0 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u)); /* 0x0D04AA-0x0D04AE */
    wr16(m, a6 + 0x0Au, d0);                                      /* 0x0D04B2 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    wr8(m, a6 + 0x6Bu, 0u);                                       /* 0x0D04B6 */
    r->a[7] += 4u;                                                /* 0x0D04BA rts */
    return 0;
}
