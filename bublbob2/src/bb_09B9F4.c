/* ROM 0x09B9F4: discard the 2-byte Line-A argument, restore D0-D2/A0 from
 * the stack, and return.
 * Fix: the capture stops at the 0x09B9FA rts (SP = entry+2+16), so the rts
 * must not pop the return address: drop the trailing +4. */
#include "bb_auto.h"

int Bb_09B9F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] + 2u;                /* 0x09B9F4 addq.l #2,a7 */

    r->d[0] = rd32(m, sp + 0u);                /* 0x09B9F6 movem.l (a7)+,d0-d2/a0 */
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->a[0] = rd32(m, sp + 12u);
    r->a[7] = sp + 16u;                        /* 0x09B9FA rts: capture exits here */
    return 0;
}
