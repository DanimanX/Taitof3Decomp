/* ROM 0x0D5700: schedule 0x0D56E0 as the enemy's next handler. */
#include "bb_auto.h"

int Bb_0D5700(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4], 0x000D56E0u);           /* 0x0D5700 */
    r->a[7] += 4u;                            /* 0x0D5706 */
    return 0;
}
