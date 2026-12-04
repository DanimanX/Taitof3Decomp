/* ROM 0x0D9DE0: move horizontally and reverse facing upon hitting a wall. */
#include "bb_auto.h"

int Bb_0D9DE0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], x = rd32(m, a6 + 6u), speed = r->d[5];

    if (rd8(m, a6 + 0x66u) == 0u) {           /* 0x0D9DE0-0x0D9DE4 */
        wr32(m, a6 + 6u, x + speed);          /* 0x0D9DE6 */
        if (rd8(m, a6 + 1u) & 0x04u) {       /* 0x0D9DEA-0x0D9DF0 */
            wr8(m, a6 + 3u, rd8(m, a6 + 3u) | 1u); /* 0x0D9DF2 */
            wr8(m, a6 + 0x66u, 1u);           /* 0x0D9DF8 */
            wr32(m, a6 + 6u, x);              /* 0x0D9DFE */
        }
    } else {                                   /* 0x0D9E02 */
        wr32(m, a6 + 6u, x - speed);          /* 0x0D9E04 */
        if (rd8(m, a6 + 1u) & 0x08u) {       /* 0x0D9E08-0x0D9E0E */
            wr8(m, a6 + 3u, rd8(m, a6 + 3u) & ~1u); /* 0x0D9E10 */
            wr8(m, a6 + 0x66u, 0u);           /* 0x0D9E16 */
            wr32(m, a6 + 6u, x);              /* 0x0D9E1A */
        }
    }
    r->a[7] += 4u;                             /* 0x0D9E1E */
    return 0;
}
