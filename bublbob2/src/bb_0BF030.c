/* ROM 0x0BF030: move horizontally and reverse when the current direction hits a wall. */
#include "bb_auto.h"

int Bb_0BF030(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint32_t x = rd32(m, enemy + 6u);
    uint32_t speed = r->d[5];

    if (rd8(m, enemy + 0x62u) == 0u) {                   /* 0x0BF030–0x0BF034 */
        wr32(m, enemy + 6u, x + speed);                  /* 0x0BF036 */
        if (rd8(m, enemy + 1u) & 4u) {                   /* 0x0BF03A–0x0BF040 */
            wr8(m, enemy + 3u, rd8(m, enemy + 3u) | 1u); /* 0x0BF042 */
            wr8(m, enemy + 0x62u, 1u);                   /* 0x0BF048 */
        }
    } else {
        wr32(m, enemy + 6u, x - speed);                  /* 0x0BF050 */
        if (rd8(m, enemy + 1u) & 8u) {                   /* 0x0BF054–0x0BF05A */
            wr8(m, enemy + 3u, rd8(m, enemy + 3u) & 0xFEu); /* 0x0BF05C */
            wr8(m, enemy + 0x62u, 0u);                   /* 0x0BF062 */
        }
    }

    r->a[7] += 4u;                                       /* 0x0BF04E, 0x0BF066 */
    return 0;
}
