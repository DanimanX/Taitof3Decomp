/* ROM 0x02FDA8: Initialize CPU decision callbacks and save the script stack. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02FDA8(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002FDB0u: goto L_02FDB0;
    case 0x0002FDDAu: goto L_02FDDA;
    default: goto L_02FDA8;
    }

L_02FDA8:
    r->a[2] = rd32(m, r->a[7]);                                        /* 0x02FDA8 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    push_long(m, r, 0x0002FDB0u);                                        /* 0x02FDAA jsr $2a522.l */
    return leave(r, 0x0002A522u);
L_02FDB0:
    wr32(m, r->a[2] + 0x100u, 0x30326u);                               /* 0x02FDB0 move.l #$30326, $100(a2) */
    wr32(m, r->a[2] + 0x104u, 0x302E0u);                               /* 0x02FDB8 move.l #$302e0, $104(a2) */
    wr32(m, r->a[2] + 0x108u, 0x30132u);                               /* 0x02FDC0 move.l #$30132, $108(a2) */
    wr32(m, r->a[2] + 0x10Cu, 0x30132u);                               /* 0x02FDC8 move.l #$30132, $10c(a2) */
    wr16(m, r->a[2] + 0x11Eu, 0u);                                     /* 0x02FDD0 clr.w $11e(a2) */
    push_long(m, r, 0x0002FDDAu);                                        /* 0x02FDD4 jsr $2a596.l */
    return leave(r, 0x0002A596u);
L_02FDDA:
    wr32(m, r->a[2] + 0x120u, r->a[7]);                                /* 0x02FDDA move.l a7, $120(a2) */
    return leave(r, 0x0002FDDEu);
}
