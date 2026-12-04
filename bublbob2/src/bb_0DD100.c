/* ROM 0x0DD100: move down, then reset above the screen for the slow descent. */
#include "bb_auto.h"

int Bb_0DD100(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    wr8(m, a6 + 3u, rd8(m, a6 + 3u) | 0x40u);       /* 0x0DD100 */
    wr8(m, a6 + 2u, rd8(m, a6 + 2u) | 0x40u);       /* 0x0DD106 */
    uint16_t y = (uint16_t)(rd16(m, a6 + 0xAu) + 8u);
    wr16(m, a6 + 0xAu, y);                            /* 0x0DD10C */
    if ((int16_t)y >= 0x160) {                        /* 0x0DD112-0x0DD118 */
        wr8(m, a6 + 0x73u, rd8(m, a6 + 0x73u) + 1u); /* 0x0DD11A */
        wr16(m, a6 + 6u, 0xA0u);                    /* 0x0DD11E */
        wr16(m, a6 + 0xAu, 0xFFF0u);                 /* 0x0DD124 */
        wr16(m, a6 + 0x5Au, 0xB0u);                 /* 0x0DD12A */
    }
    r->a[7] += 4u;                                   /* 0x0DD130 */
    return 0;
}
