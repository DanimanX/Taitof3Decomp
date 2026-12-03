/* ROM 0x0C9EDE: advance enemy A6 horizontally by D5 according to facing +0x66
 * (0 = right, nonzero = left) and update facing bits in +0 and +3. */
#include "bb_auto.h"

int Bb_0C9EDE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x66u) == 0u) {                 /* 0x0C9EDE-0x0C9EE2 */
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) + r->d[5]); /* 0x0C9EE4 */
        wr8(m, a6, (uint8_t)(rd8(m, a6) & ~0x02u)); /* 0x0C9EE8 */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~0x01u)); /* 0x0C9EEC */
    } else {
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) - r->d[5]); /* 0x0C9EF4 */
        wr8(m, a6, (uint8_t)(rd8(m, a6) | 0x02u));  /* 0x0C9EF8 */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 0x01u)); /* 0x0C9EFC */
    }
    r->a[7] += 4u;                                  /* 0x0C9EF2 / 0x0C9F02 rts */
    return 0;
}
