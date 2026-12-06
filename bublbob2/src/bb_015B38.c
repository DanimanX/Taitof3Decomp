/* ROM 0x015B38: type 4 wall handler: bsr 0x0163C6, then rts. */
#include "bb_auto.h"

int Bb_015B38(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00015B3Cu);               /* 0x015B38 bsr.w 0x0163C6 */
    if (Bb_0163C6(m, r) < 0)
        return -1;
    r->a[7] += 4u;                              /* 0x015B3C rts */
    return 0;
}
