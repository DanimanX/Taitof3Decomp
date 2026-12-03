/* ROM 0x0CBBA4: move diagonally by (-D5, +D5) and set facing bit 0. */
#include "bb_auto.h"

int Bb_0CBBA4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint32_t step = r->d[5];

    wr32(m, a6 + 6u, rd32(m, a6 + 6u) - step);         /* 0x0CBBA4 */
    wr32(m, a6 + 0xAu, rd32(m, a6 + 0xAu) + step);     /* 0x0CBBA8 */
    wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 1u));  /* 0x0CBBAC */
    r->a[7] += 4u;                                     /* 0x0CBBB2 rts */
    return 0;
}
