/* ROM 0x0CBB84: move diagonally by (+D5, -D5) and clear facing bit 0. */
#include "bb_auto.h"

int Bb_0CBB84(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint32_t step = r->d[5];

    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + step);       /* 0x0CBB84 */
    wr32(m, a6 + 0xAu, rd32(m, a6 + 0xAu) - step);   /* 0x0CBB88 */
    wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~1u)); /* 0x0CBB8C */
    r->a[7] += 4u;                                    /* 0x0CBB92 rts */
    return 0;
}
