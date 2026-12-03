/* ROM 0x09B9F4: discard the 2-byte Line-A argument, restore D0-D2/A0 from
 * the stack, and return. */
#include "bb_auto.h"

int Bb_09B9F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] + 2u;                /* 0x09B9F4 addq.l #2,a7 */

    r->d[0] = rd32(m, sp + 0u);                /* 0x09B9F6 movem.l (a7)+,d0-d2/a0 */
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->a[0] = rd32(m, sp + 12u);
    r->a[7] = sp + 16u + 4u;                   /* 0x09B9FA rts */
    return 0;
}
