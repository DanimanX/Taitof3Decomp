/* ROM 0x0DA28A: move horizontally by D5 and update the facing bits. */
#include "bb_auto.h"

int Bb_0DA28A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    uint32_t x = rd32(m, obj + 6u);

    if (rd8(m, obj + 0x68u) == 0u) {            /* 0x0DA28A-0x0DA28E */
        wr32(m, obj + 6u, x + r->d[5]);         /* 0x0DA290 */
        wr8(m, obj, rd8(m, obj) & ~2u);         /* 0x0DA294 */
        wr8(m, obj + 3u, rd8(m, obj + 3u) & ~1u); /* 0x0DA298 */
    } else {
        wr32(m, obj + 6u, x - r->d[5]);         /* 0x0DA2A0 */
        wr8(m, obj, rd8(m, obj) | 2u);          /* 0x0DA2A4 */
        wr8(m, obj + 3u, rd8(m, obj + 3u) | 1u); /* 0x0DA2A8 */
    }

    r->a[7] += 4u;                             /* 0x0DA29E / 0x0DA2AE */
    return 0;
}
