/* ROM 0x0D7A34: move horizontally and reverse direction at a wall. */
#include "bb_auto.h"

int Bb_0D7A34(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6], x = rd32(m, obj + 6u);
    uint32_t speed = r->d[5];

    if (rd8(m, obj + 0x60u) == 0u) {                 /* 0x0D7A34-0x0D7A38 */
        wr32(m, obj + 6u, x + speed);                /* 0x0D7A3A */
        if (rd8(m, obj + 1u) & 4u) {                 /* 0x0D7A3E-0x0D7A44 */
            wr8(m, obj + 3u, rd8(m, obj + 3u) | 1u); /* 0x0D7A46 */
            wr8(m, obj + 0x60u, 1u);                 /* 0x0D7A4C */
            wr32(m, obj + 6u, rd32(m, obj + 6u) - speed); /* 0x0D7A52 */
        }
    } else {
        wr32(m, obj + 6u, x - speed);                /* 0x0D7A58 */
        if (rd8(m, obj + 1u) & 8u) {                 /* 0x0D7A5C-0x0D7A62 */
            wr8(m, obj + 3u, rd8(m, obj + 3u) & ~1u); /* 0x0D7A64 */
            wr8(m, obj + 0x60u, 0u);                 /* 0x0D7A6A */
            wr32(m, obj + 6u, rd32(m, obj + 6u) + speed); /* 0x0D7A6E */
        }
    }
    r->a[7] += 4u;                                    /* 0x0D7A56, 0x0D7A72 */
    return 0;
}
