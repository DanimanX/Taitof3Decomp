/* ROM 0x0D9D9E: start state 3 when idle and the enemy has counted 30 turns. */
#include "bb_auto.h"

int Bb_0D9D9E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x64u) == 0u && rd8(m, a6 + 0x6Au) == 0x1Eu) { /* 0x0D9D9E-0x0D9DAA */
        wr8(m, a6 + 0x6Au, 0u);               /* 0x0D9DAC */
        wr8(m, a6 + 0x64u, 3u);               /* 0x0D9DB0 */
    }
    r->a[7] += 4u;                             /* 0x0D9DB6 */
    return 0;
}
