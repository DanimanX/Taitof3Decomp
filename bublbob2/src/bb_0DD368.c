/* ROM 0x0DD368: move along the current heading and reverse at the corresponding wall. */
#include "bb_auto.h"

int Bb_0DD368(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    uint32_t x = rd32(m, obj + 6u);

    if (rd8(m, obj + 0x62u) == 0u) {            /* 0x0DD368-0x0DD36C */
        wr32(m, obj + 6u, x + r->d[5]);        /* 0x0DD36E */
        wr8(m, obj + 3u, rd8(m, obj + 3u) & ~1u); /* 0x0DD372 */
        if (rd8(m, obj + 1u) & 4u) {           /* 0x0DD378-0x0DD37E */
            wr8(m, obj + 0x62u, 1u);           /* 0x0DD380 */
            wr8(m, obj + 3u, rd8(m, obj + 3u) | 1u); /* 0x0DD386-0x0DD38C */
        }
    } else {
        wr32(m, obj + 6u, x - r->d[5]);        /* 0x0DD38E */
        wr8(m, obj + 3u, rd8(m, obj + 3u) | 1u); /* 0x0DD392 */
        if (rd8(m, obj + 1u) & 8u) {           /* 0x0DD398-0x0DD39E */
            wr8(m, obj + 0x62u, 0u);           /* 0x0DD3A0 */
            wr8(m, obj + 3u, rd8(m, obj + 3u) & ~1u); /* 0x0DD3A4 */
        }
    }
    r->a[7] += 4u;                             /* 0x0DD3AA */
    return 0;
}
