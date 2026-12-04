/* ROM 0x0D812E: request a jump after exactly 30 turns. */
#include "bb_auto.h"

int Bb_0D812E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t actor = r->a[6];
    if (rd8(m, actor + 0x64u) == 0u &&                            /* 0x0D8132 */
        rd8(m, actor + 0x6Au) == 30u) {                           /* 0x0D8134-0x0D813A */
        wr8(m, actor + 0x6Au, 0u);                               /* 0x0D813C */
        wr8(m, actor + 0x64u, 3u);                               /* 0x0D8140 */
    }
    r->a[7] += 4u;                                                /* 0x0D8146 */
    return 0;
}
