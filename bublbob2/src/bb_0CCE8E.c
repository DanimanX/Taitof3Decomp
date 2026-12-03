/* ROM 0x0CCE8E: move the boss diagonally by (-D5, -D5). */
#include "bb_auto.h"

int Bb_0CCE8E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint32_t step = r->d[5];

    wr32(m, a6 + 6u, rd32(m, a6 + 6u) - step);       /* 0x0CCE8E */
    wr32(m, a6 + 0xAu, rd32(m, a6 + 0xAu) - step);   /* 0x0CCE92 */
    r->a[7] += 4u;                                    /* 0x0CCE96 rts */
    return 0;
}
