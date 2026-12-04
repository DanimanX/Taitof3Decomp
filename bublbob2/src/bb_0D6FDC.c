/* ROM 0x0D6FDC: move horizontally by D5 and update the facing bit. */
#include "bb_auto.h"

int Bb_0D6FDC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint32_t x = rd32(m, enemy + 6u);
    uint8_t flags = rd8(m, enemy + 3u);

    if (rd8(m, enemy + 0x66u) == 0u) {          /* 0x0D6FDC-0x0D6FE0 */
        wr32(m, enemy + 6u, x + r->d[5]);      /* 0x0D6FE2 */
        wr8(m, enemy + 3u, flags & ~1u);      /* 0x0D6FE6 */
    } else {
        wr32(m, enemy + 6u, x - r->d[5]);      /* 0x0D6FEE */
        wr8(m, enemy + 3u, flags | 1u);       /* 0x0D6FF2 */
    }
    r->a[7] += 4u;                            /* 0x0D6FEC, 0x0D6FF8 */
    return 0;
}
