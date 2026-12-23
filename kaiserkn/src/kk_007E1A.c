/* ROM 0x007E1A: test mode, SOUND TEST item: open its menu (table 0x007E28). Exit: r->pc = 0x009264 */
#include "kk_auto.h"

int Kk_007E1A(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[0] = 0x61CC3Cu;                                             /* 0x007E1A lea.l $61cc3c.l, a0 */
    r->a[1] = 0x007E28u;                                             /* 0x007E20 lea.l $7e28(pc), a1 */
    r->pc = 0x009264u;                                               /* 0x007E24 jmp $9264(pc) */
    return 0;
}
