/* ROM 0x033FC8: AI handlers 0x033FC8-0x033FCF (bhi 033CB4), ending in 0x0341F4 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_033FC8(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[0] = 0x033FD0u;                                               /* 0x033FC8 lea.l $33fd0(pc), a0 */
    return leave(r, 0x0341F4u);                                        /* 0x033FCC bra.w $341f4 */
}
