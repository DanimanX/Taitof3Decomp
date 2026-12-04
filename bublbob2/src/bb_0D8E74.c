/* ROM 0x0D8E74: step right or reverse at a right wall. */

#include "bb_auto.h"

int Bb_0D8E74(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    if (rd8(m, enemy + 1u) & 4u) {                  /* 0x0D8E74-0x0D8E7A */
        wr8(m, enemy + 0x60u, 1u);                  /* 0x0D8E7C-0x0D8E82 */
    } else {
        wr8(m, enemy + 0x68u, rd8(m, enemy + 0x68u) + 1u); /* 0x0D8E84 */
        wr32(m, enemy + 6u, rd32(m, enemy + 6u) + 0x10000u); /* 0x0D8E88 */
        wr8(m, enemy + 3u, rd8(m, enemy + 3u) & 0xFEu); /* 0x0D8E90 */
    }
    r->a[7] += 4u;                                  /* 0x0D8E96 */
    return 0;
}
