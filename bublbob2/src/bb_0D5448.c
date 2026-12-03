/* ROM 0x0D5448: enter state 3 after the enemy reaches 30 turns. */
#include "bb_auto.h"

int Bb_0D5448(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    if (rd8(m, enemy + 0x64u) == 0u &&       /* 0x0D5448-0x0D544C */
        rd8(m, enemy + 0x6Au) == 0x1Eu) {    /* 0x0D544E-0x0D5454 */
        wr8(m, enemy + 0x6Au, 0u);            /* 0x0D5456 */
        wr8(m, enemy + 0x64u, 3u);            /* 0x0D545A */
    }
    r->a[7] += 4u;                            /* 0x0D5460 */
    return 0;
}
