/* ROM 0x0D72EC: when idle, start state 3 on the thirtieth turn. */
#include "bb_auto.h"

int Bb_0D72EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    if (rd8(m, enemy + 0x64u) == 0u &&       /* 0x0D72EC-0x0D72F0 */
        rd8(m, enemy + 0x6Au) == 0x1Eu) {    /* 0x0D72F2-0x0D72F8 */
        wr8(m, enemy + 0x6Au, 0u);            /* 0x0D72FA */
        wr8(m, enemy + 0x64u, 3u);            /* 0x0D72FE */
    }
    r->a[7] += 4u;                            /* 0x0D7304 */
    return 0;
}
