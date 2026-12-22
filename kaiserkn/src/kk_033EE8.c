/* ROM 0x033EE8: AI handlers 0x033EE8-0x033EEF (bhi 033CAC), ending in 0x0341F4 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_033EE8(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[0] = 0x033EF0u;                                               /* 0x033EE8 lea.l $33ef0(pc), a0 */
    return leave(r, 0x0341F4u);                                        /* 0x033EEC bra.w $341f4 */
}
