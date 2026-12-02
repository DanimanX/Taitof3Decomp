/* ROM 0x0C7354: move and animate an effect, switching to its ending animation on a wall hit. */
#include "bb_auto.h"

int Bb_0C7354(const f3mem_t *m, f3regs_t *r)
{
    uint32_t effect = r->a[6];
    if (rd8(m, effect + 1u) & 2u) { /* 0x0C7354–0x0C735A */
        wr32(m, r->a[4], 0x0C73A6u); /* 0x0C735C */
        wr32(m, effect + 0x38u, 0x0C3014u); /* 0x0C7362 */
        wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C736A */
        wr16(m, effect + 0x3Cu, 0u); /* 0x0C7370 */
        wr8(m, effect + 2u, rd8(m, effect + 2u) & ~0x80u); /* 0x0C7376 */
    } else {
        r->d[0] = rd32(m, effect + 0x2Cu); /* 0x0C737E */
        wr32(m, effect + 6u, rd32(m, effect + 6u) + r->d[0]); /* 0x0C7382 */
    }

    uint32_t velocity = rd32(m, effect + 0x2Cu);
    wr8(m, effect + 3u, (rd8(m, effect + 3u) & ~1u) | (velocity >> 31)); /* 0x0C7386–0x0C7392 */
    push_long(m, r, effect); /* 0x0C7398 */
    push_long(m, r, 0x0C73A0u); /* 0x0C739A */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u; /* 0x0C73A0 */
    r->a[7] += 4u; /* 0x0C73A4 */
    return 0;
}
