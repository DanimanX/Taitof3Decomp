/* ROM 0x0DAA0E: move horizontally and set the facing bit outside state 3. */
#include "bb_auto.h"

int Bb_0DAA0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];

    if (rd8(m, obj + 0x6Cu) != 3u) {                  /* 0x0DAA0E-0x0DAA14 */
        if (rd8(m, obj + 0x66u) == 0u) {              /* 0x0DAA16-0x0DAA1A */
            wr32(m, obj + 6u, rd32(m, obj + 6u) + r->d[5]); /* 0x0DAA1C */
            wr8(m, obj + 3u, rd8(m, obj + 3u) & ~1u); /* 0x0DAA20-0x0DAA26 */
        } else {
            wr32(m, obj + 6u, rd32(m, obj + 6u) - r->d[5]); /* 0x0DAA28 */
            wr8(m, obj + 3u, rd8(m, obj + 3u) | 1u);  /* 0x0DAA2C */
        }
    }
    r->a[7] += 4u;                                    /* 0x0DAA32 */
    return 0;
}
