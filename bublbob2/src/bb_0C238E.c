/* ROM 0x0C238E: move horizontally and set the facing bit. */
#include "bb_auto.h"

int Bb_0C238E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    if (rd8(m, enemy + 0x6Du) == 0u) { /* 0x0C238E */
        if (rd8(m, enemy + 0x68u) == 0u) { /* 0x0C2394 */
            wr32(m, enemy + 6u, rd32(m, enemy + 6u) + r->d[5]); /* 0x0C239A */
            wr8(m, enemy + 3u, rd8(m, enemy + 3u) & ~1u); /* 0x0C239E */
        } else {
            wr32(m, enemy + 6u, rd32(m, enemy + 6u) - r->d[5]); /* 0x0C23A6 */
            wr8(m, enemy + 3u, rd8(m, enemy + 3u) | 1u); /* 0x0C23AA */
        }
    }
    r->a[7] += 4u; /* 0x0C23A4, 0x0C23B0 */
    return 0;
}
