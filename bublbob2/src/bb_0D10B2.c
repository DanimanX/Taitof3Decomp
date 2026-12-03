/* ROM 0x0D10B2: position child A6 at A0 + (+0x62, +0x64) and ensure anim script 0x000CDE64. */
#include "bb_auto.h"

int Bb_0D10B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a6 = r->a[6];
    uint16_t d0;

    d0 = (uint16_t)(rd16(m, a0 + 0x06u) + rd16(m, a6 + 0x62u)); /* 0x0D10B2-0x0D10B6 */
    wr16(m, a6 + 0x06u, d0);                                     /* 0x0D10BA */
    d0 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u)); /* 0x0D10BE-0x0D10C2 */
    wr16(m, a6 + 0x0Au, d0);                                     /* 0x0D10C6 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;

    if (rd32(m, a6 + 0x26u) != 0x000CDE64u) {                    /* 0x0D10CA-0x0D10D2 */
        wr32(m, a6 + 0x26u, 0x000CDE64u);                        /* 0x0D10D4 */
        wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u));                /* 0x0D10DC */
        wr16(m, a6 + 0x2Eu, 0u);                                 /* 0x0D10E2 */
        wr32(m, a6 + 0x66u, rd32(m, a6 + 0x26u));                /* 0x0D10E6 */
    }
    r->a[7] += 4u;                                               /* 0x0D10EC rts */
    return 0;
}
