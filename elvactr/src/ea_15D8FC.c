/* ROM 0x15D8FC: store 2 into work RAM at A4+0x54 */
#include "ea_auto.h"

int Ea_15D8FC(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4] + 0x54, 2);                     /* 0x15D8FC move.w #$2, 54(a4) */
    r->a[7] = r->a[7] + 4;                          /* 0x15D902 rts */
    return 0;
}
