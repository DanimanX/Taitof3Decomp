/* ROM 0x01B95A: thunk tail-jumping to 0x00569C (fighter back-walk / block decision state). */
#include "kk_auto.h"

int Kk_01B95A(const f3mem_t *m, f3regs_t *r)
{
    return (r->pc = 0x00569Cu, Kk_00569C(m, r));                                       /* 0x01B95A jmp $569c.w */
}
