/* ROM 0x033DD2: AI handlers 0x033DD2-0x033DEB (bhi 033CA4), ending in 0x0341F4, 0x03422C */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_033DD2(const f3mem_t *m, f3regs_t *r)
{
    if (rd32(m, r->a[3] + 0x34u) == 0u) return leave(r, 0x03422Cu);    /* 0x033DD2 tst.l $34(a3); 0x033DD6 beq.w $3422c */
    if (rd16(m, r->a[3] + 0x5Au) == 6u) return leave(r, 0x03422Cu);    /* 0x033DDA cmpi.w #$6, $5a(a3); 0x033DE0 beq.w $3422c */
    r->a[0] = 0x033DECu;                                               /* 0x033DE4 lea.l $33dec(pc), a0 */
    return leave(r, 0x0341F4u);                                        /* 0x033DE8 bra.w $341f4 */
}
