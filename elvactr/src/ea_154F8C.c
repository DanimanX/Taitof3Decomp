/* ROM 0x154F8C: tail-jump thunk — hand this object's step to the 0x003AA0
 * task trampoline (which reads the A4+0x14 handler and jumps to it).
 *
 *   154F8C  jmp $3AA0.l
 *
 * A `jmp` pushes no return address, so the caller's PC stays on the stack and
 * the target's own rts pops it: entering Ea_003AA0() without a push_long
 * reproduces the ROM exactly, and its a[7] += 4 accounts for that pop. */
#include "ea_auto.h"

int Ea_154F8C(const f3mem_t *m, f3regs_t *r)
{
    return Ea_003AA0(m, r);                        /* 0x154F8C jmp $3AA0.l */
}
