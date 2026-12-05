/* ROM 0x01C116: the "no reaction" entry of the object state table at
 * 0x01C11E (state 0, and the fall-through case 4): a nop, then the tail of
 * 0x01C056 - restore d0/a0-a1/a6 from the stack (saved by 0x01C056's
 * movem.l at 0x01C056) and return to 0x01C056's caller. Nothing is written.
 * Capture: injected call (inj at 0x01B6E0) with four stack longs; exit PC is
 * the return address the rts pops. */
#include "bb_auto.h"

int Bb_01C116(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    /* 0x01C116 nop */
    r->d[0] = rd32(m, sp);                     /* 0x01C118 movem.l (a7)+,d0/a0-a1/a6 (mask 0x4301) */
    r->a[0] = rd32(m, sp + 4u);
    r->a[1] = rd32(m, sp + 8u);
    r->a[6] = rd32(m, sp + 12u);
    r->a[7] = sp + 16u;
    r->a[7] += 4u;                             /* 0x01C11C rts */
    return 0;
}
