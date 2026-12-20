/* ROM 0x00F9AC: tail-jump thunk to fighter stun/dizzy state 0x00609C. */
#include "kk_auto.h"

int Kk_00F9AC(const f3mem_t *m, f3regs_t *r)
{
    return Kk_00609C(m, r);                                        /* 0x00F9AC jmp $609c.w */
}
