/* ROM 0x01A18E: thunk tail-jumping to 0x00569C (fighter back-walk / block decision state). */
#include "kk_auto.h"

int Kk_01A18E(const f3mem_t *m, f3regs_t *r)
{
    return (r->pc = 0x00569Cu, Kk_00569C(m, r));                                       /* 0x01A18E jmp $569c.w */
}
