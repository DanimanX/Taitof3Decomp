/* ROM 0x003FE4: tail-dispatch through the per-object hook at A4+0x18.  The
 * routine reads the longword there and jumps to it without touching any
 * register, memory byte or the stack: the target's rts consumes the return
 * address the object's caller left at SP, so the hook's result is the
 * routine's result.  Every captured object carries 0x0A8BA4 (the
 * wounded/hit actor tick, already translated). */
#include "ea_auto.h"

int Ea_003FE4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t target;

    /* 0x003FE4 jmp ([$18, a4]) */
    target = rd32(m, r->a[4] + 0x18u);
    if (target == 0x000A8BA4u) {
        /* tail jump: pass the registers and the untouched stack straight on */
        return Ea_0A8BA4(m, r);
    }

    /* a hook target that is not decompiled yet */
    r->a[7] += 4u;
    return -1;
}
