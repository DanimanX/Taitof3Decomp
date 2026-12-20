/* ROM 0x016120: tail-jump thunk to ROM 0x00609C (fighter stun/dizzy state 0x0F). */
#include "kk_auto.h"

int Kk_016120(const f3mem_t *m, f3regs_t *r)
{
    return Kk_00609C(m, r);                                        /* 0x016120 jmp $609c.w */
}
