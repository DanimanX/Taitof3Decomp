/* ROM 0x035690: AI handlers 0x035690-0x035699 (bhi 035612), ending in 0x0341F4 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_035690(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[0] = 0x03569Au;                                               /* 0x035690 lea.l $3569a.l, a0 */
    return leave(r, 0x0341F4u);                                        /* 0x035696 bra.w $341f4 */
}
