/* ROM 0x0D6300: apply horizontal speed and update the facing bit. */
#include "bb_auto.h"

int Bb_0D6300(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];
    uint32_t x = rd32(m, object + 6u);
    uint8_t flags = rd8(m, object + 3u);

    if (rd8(m, object + 0x68u) == 0u) { /* 0x0D6300-0x0D6304 */
        wr32(m, object + 6u, x + r->d[5]); /* 0x0D6306 */
        wr8(m, object + 3u, flags & 0xFEu); /* 0x0D630A */
    } else {
        wr32(m, object + 6u, x - r->d[5]); /* 0x0D6312 */
        wr8(m, object + 3u, flags | 1u); /* 0x0D6316 */
    }
    r->a[7] += 4u; /* 0x0D6310 / 0x0D631C */
    return 0;
}
