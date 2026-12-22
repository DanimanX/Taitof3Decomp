/* ROM 0x0340F0: AI handlers 0x0340F0-0x0340F7 (bra 033CB8), ending in 0x0341F4 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_0340F0(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[0] = 0x0340F8u;                                               /* 0x0340F0 lea.l $340f8(pc), a0 */
    return leave(r, 0x0341F4u);                                        /* 0x0340F4 bra.w $341f4 */
}
