/* ROM 0x0336D0: AI handlers 0x0336D0-0x0336D9 (bra 032CDA), ending in 0x03374C */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_0336D0(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[0] = 0x031F58u;                                               /* 0x0336D0 lea.l $31f58.l, a0 */
    return leave(r, 0x03374Cu);                                        /* 0x0336D6 bra.w $3374c */
}
