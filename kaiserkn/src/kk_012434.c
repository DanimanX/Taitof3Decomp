/* ROM 0x012434: thunk jmp $569C.w (fighter walk-backward / stand-guard state handler). */
#include "kk_auto.h"

int Kk_012434(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x00569Cu) return (r->pc = 0x00569Cu, Kk_00569C(m, r));
    return (r->pc = 0x00569Cu, Kk_00569C(m, r));                                       /* 0x012434 jmp $569c.w */
}
