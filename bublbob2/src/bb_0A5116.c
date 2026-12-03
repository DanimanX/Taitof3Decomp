/* ROM 0x0A5116: move the four credit sprites left and retire them past x=-64. */
#include "bb_auto.h"

int Bb_0A5116(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sprite = r->a[5] - 0x6B38u;       /* 0x0A5116 */

    for (unsigned i = 0; i < 4u; i++) {       /* 0x0A511A / 0x0A513A */
        if (rd8(m, sprite) != 0u) {           /* 0x0A511E / 0x0A5122 */
            uint32_t x = rd32(m, sprite + 6u) - 0x18000u;

            wr32(m, sprite + 6u, x);          /* 0x0A5124 */
            if ((int16_t)(x >> 16) <= -64)    /* 0x0A512C / 0x0A5132 */
                wr16(m, sprite, 0u);          /* 0x0A5134 */
        }
        sprite += 0x20u;                      /* 0x0A5136 */
    }
    r->a[2] = sprite;
    r->d[4] |= 0xFFFFu;                       /* 0x0A513A */
    r->a[7] += 4u;                            /* 0x0A513E */
    return 0;
}
