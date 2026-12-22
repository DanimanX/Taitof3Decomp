/* ROM 0x035AF2: AI handlers 0x035AF2-0x035AFB (bra 035A02), ending in 0x0341F4 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_035AF2(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[0] = 0x035AFCu;                                               /* 0x035AF2 lea.l $35afc.l, a0 */
    return leave(r, 0x0341F4u);                                        /* 0x035AF8 bra.w $341f4 */
}
