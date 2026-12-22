/* ROM 0x035A7C: AI handlers 0x035A7C-0x035A85 (bhi 0359FE), ending in 0x0341F4 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_035A7C(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[0] = 0x035A86u;                                               /* 0x035A7C lea.l $35a86.l, a0 */
    return leave(r, 0x0341F4u);                                        /* 0x035A82 bra.w $341f4 */
}
