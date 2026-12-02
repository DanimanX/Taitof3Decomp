/* ROM 0x0BFD7A: move horizontally toward the target and update the facing bit. */
#include "bb_auto.h"

int Bb_0BFD7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    r->d[0] = rd32(m, a6 + 0x28u);                                  /* 0x0BFD7A */
    wr32(m, a6 + 0x24u, rd32(m, a6 + 0x24u) + r->d[0]);             /* 0x0BFD7E */
    r->d[1] = rd32(m, r->a[0] + 6u);                                /* 0x0BFD82 */
    uint32_t x = rd32(m, a6 + 6u);
    uint8_t flags = rd8(m, a6);
    if ((int32_t)r->d[1] > (int32_t)x) {                            /* 0x0BFD86–0x0BFD8A */
        wr8(m, a6, flags & 0xFDu);                                  /* 0x0BFD8C */
        wr32(m, a6 + 6u, x + r->d[0]);                              /* 0x0BFD90 */
    } else {
        wr8(m, a6, flags | 2u);                                     /* 0x0BFD96 */
        wr32(m, a6 + 6u, x - r->d[0]);                              /* 0x0BFD9A */
    }
    r->a[7] += 4u;                                                   /* 0x0BFD94, 0x0BFD9E */
    return 0;
}
