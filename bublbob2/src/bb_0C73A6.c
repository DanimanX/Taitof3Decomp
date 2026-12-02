/* ROM 0x0C73A6: advance an effect’s ending animation and free it when the animation completes. */
#include "bb_auto.h"

int Bb_0C73A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t effect = r->a[6];
    if (rd8(m, effect + 2u) & 0x80u) { /* 0x0C73A6–0x0C73AC */
        wr32(m, effect, 0u); /* 0x0C73AE */
    } else {
        uint32_t velocity = rd32(m, effect + 0x2Cu);
        wr8(m, effect + 3u, (rd8(m, effect + 3u) & ~1u) | (velocity >> 31)); /* 0x0C73B2–0x0C73BE */
        push_long(m, r, effect); /* 0x0C73C4 */
        push_long(m, r, 0x0C73CCu); /* 0x0C73C6 */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u; /* 0x0C73CC */
    }
    r->a[7] += 4u; /* 0x0C73D0 */
    return 0;
}
