/* ROM 0x0BFD56: switch axis and pause after accumulating enough travel. */
#include "bb_auto.h"

int Bb_0BFD56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    r->d[0] = rd32(m, a6 + 0x24u);                                  /* 0x0BFD56 */
    if (r->d[0] & 0x80000000u)                                     /* 0x0BFD5A–0x0BFD5C */
        r->d[0] = 0u - r->d[0];                                     /* 0x0BFD5E */
    if ((int32_t)r->d[0] >= 0x440000) {                             /* 0x0BFD60–0x0BFD66 */
        wr8(m, a6 + 0x22u, rd8(m, a6 + 0x22u) ^ 1u);                /* 0x0BFD68 */
        wr32(m, a6 + 0x24u, 0u);                                    /* 0x0BFD6E */
        wr8(m, a6 + 0x35u, 1u);                                     /* 0x0BFD72 */
    }
    r->a[7] += 4u;                                                   /* 0x0BFD78 */
    return 0;
}
