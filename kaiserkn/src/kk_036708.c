/* ROM 0x036708: AI handlers 0x036708-0x036713 (beq 0363C6), ending in 0x0337C8, 0x03380C */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_036708(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[2] + 0x138u) == 0u) return leave(r, 0x03380Cu);   /* 0x036708 tst.w $138(a2); 0x03670C beq.w $3380c */
    return leave(r, 0x0337C8u);                                        /* 0x036710 bra.w $337c8 */
}
