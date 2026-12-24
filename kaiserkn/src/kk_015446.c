/* ROM 0x015446: tail-jump thunk to ROM 0x00569C (fighter back-walk / auto-guard state transition). */
#include "kk_auto.h"

int Kk_015446(const f3mem_t *m, f3regs_t *r)
{
    return (r->pc = 0x00569Cu, Kk_00569C(m, r));                                       /* 0x015446 jmp $569c.w */
}
