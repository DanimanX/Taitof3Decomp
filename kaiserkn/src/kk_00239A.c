/* ROM 0x00239A: unused branch into the digit loop of 0x00239C (exit r->pc = 0x0023A6). */
#include "kk_auto.h"

int Kk_00239A(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->pc = 0x0023A6u;                                               /* 0x00239A bra.b $23a6 */
    return 0;
}
