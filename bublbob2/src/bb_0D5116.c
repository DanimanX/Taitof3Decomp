/* ROM 0x0D5116: move horizontally by D5 and update the facing bit. */
#include "bb_auto.h"

int Bb_0D5116(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6], x = rd32(m, enemy + 6u);
    uint8_t facing = rd8(m, enemy + 3u);

    if (rd8(m, enemy + 0x66u) == 0u) {                   /* 0x0D5116–0x0D511A */
        wr32(m, enemy + 6u, x + r->d[5]);                /* 0x0D511C */
        wr8(m, enemy + 3u, facing & 0xFEu);              /* 0x0D5120 */
    } else {
        wr32(m, enemy + 6u, x - r->d[5]);                /* 0x0D5128 */
        wr8(m, enemy + 3u, facing | 1u);                  /* 0x0D512C */
    }
    r->a[7] += 4u;                                       /* 0x0D5126 / 0x0D5132 */
    return 0;
}
