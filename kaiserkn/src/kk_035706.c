/* ROM 0x035706: AI handlers 0x035706-0x03570F (bhi 03560A), ending in 0x0341F4 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_035706(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[0] = 0x035710u;                                               /* 0x035706 lea.l $35710.l, a0 */
    return leave(r, 0x0341F4u);                                        /* 0x03570C bra.w $341f4 */
}
