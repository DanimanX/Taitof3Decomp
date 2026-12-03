/* ROM 0x0A5140: scroll the thirty credit glyphs left and retire them past x=-20. */
#include "bb_auto.h"

int Bb_0A5140(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sprite = r->a[5] - 0x6AB8u;       /* 0x0A5140 */
    uint32_t speed = rd16(m, 0x0FFFFEu) == 1u ? 0x18000u : 0x30000u; /* 0x0A5156 / 0x0A515E */

    for (unsigned i = 0; i < 30u; i++) {      /* 0x0A5144 / 0x0A5176 */
        if (rd8(m, sprite) != 0u) {           /* 0x0A5148 / 0x0A514C */
            uint32_t x = rd32(m, sprite + 6u) - speed;

            wr32(m, sprite + 6u, x);          /* 0x0A514E / 0x0A5160 */
            if ((int16_t)(x >> 16) <= -20)    /* 0x0A5168 / 0x0A516E */
                wr16(m, sprite, 0u);          /* 0x0A5170 */
        }
        sprite += 0x20u;                      /* 0x0A5172 */
    }
    r->a[2] = sprite;
    r->d[4] |= 0xFFFFu;                       /* 0x0A5176 */
    r->a[7] += 4u;                            /* 0x0A517A */
    return 0;
}
