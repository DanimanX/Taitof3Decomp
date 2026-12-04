/* ROM 0x0DD0D4: move right, then set up the next pass above the screen. */
#include "bb_auto.h"

int Bb_0DD0D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    wr8(m, a6 + 3u, rd8(m, a6 + 3u) | 0x40u);       /* 0x0DD0D4 */
    wr8(m, a6 + 2u, rd8(m, a6 + 2u) | 0x40u);       /* 0x0DD0DA */
    uint16_t x = (uint16_t)(rd16(m, a6 + 6u) + 8u);
    wr16(m, a6 + 6u, x);                             /* 0x0DD0E0 */
    if ((int16_t)x >= 0x1A8) {                        /* 0x0DD0E6-0x0DD0EC */
        wr8(m, a6 + 0x73u, rd8(m, a6 + 0x73u) + 1u); /* 0x0DD0EE */
        wr16(m, a6 + 6u, 0xA0u);                    /* 0x0DD0F2 */
        wr16(m, a6 + 0xAu, 0xFFF0u);                 /* 0x0DD0F8 */
    }
    r->a[7] += 4u;                                   /* 0x0DD0FE */
    return 0;
}
