/* ROM 0x0C2AD2: advance the enemy horizontally when its state and tile allow. */
#include "bb_auto.h"

int Bb_0C2AD2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    if (rd8(m, enemy + 0x6Cu) != 3u &&                     /* 0x0C2AD2-0x0C2AD8 */
        rd16(m, enemy + 4u) != 0x265u &&                   /* 0x0C2ADA-0x0C2AE0 */
        rd16(m, enemy + 4u) != 0x266u) {                   /* 0x0C2AE2-0x0C2AE8 */
        uint32_t x = rd32(m, enemy + 6u);
        uint8_t flags = rd8(m, enemy + 3u);
        if (rd8(m, enemy + 0x66u) == 0u) {                /* 0x0C2AEA-0x0C2AEE */
            wr32(m, enemy + 6u, x + r->d[5]);             /* 0x0C2AF0 */
            wr8(m, enemy + 3u, flags & ~1u);              /* 0x0C2AF4-0x0C2AFA */
        } else {
            wr32(m, enemy + 6u, x - r->d[5]);             /* 0x0C2AFC */
            wr8(m, enemy + 3u, flags | 1u);               /* 0x0C2B00 */
        }
    }
    r->a[7] += 4u;                                        /* 0x0C2B06 */
    return 0;
}
