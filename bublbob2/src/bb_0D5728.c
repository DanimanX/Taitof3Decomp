/* ROM 0x0D5728: tail branch to the handler scheduling at 0x0D5700. */
#include "bb_auto.h"

/* ROM 0x0D5700: schedule 0x0D56E0 as the enemy's next handler. */
static int schedule_handler(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4], 0x000D56E0u);           /* 0x0D5700 */
    r->a[7] += 4u;                            /* 0x0D5706 */
    return 0;
}

int Bb_0D5728(const f3mem_t *m, f3regs_t *r)
{
    return schedule_handler(m, r);           /* 0x0D5728 bra.b */
}
