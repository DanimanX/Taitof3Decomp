/* ROM 0x0D69A8: switch to leftward movement at a right wall or move right. */
#include "bb_auto.h"

int Bb_0D69A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];
    if (rd8(m, object + 1u) & 4u) { /* 0x0D69A8-0x0D69AE */
        wr8(m, object + 0x60u, 1u); /* 0x0D69B0-0x0D69B6 */
    } else {
        wr32(m, object + 6u, rd32(m, object + 6u) + 0x10000u); /* 0x0D69B8 */
        wr8(m, object + 3u, rd8(m, object + 3u) & ~1u); /* 0x0D69C0 */
    }
    r->a[7] += 4u; /* 0x0D69C6 */
    return 0;
}
