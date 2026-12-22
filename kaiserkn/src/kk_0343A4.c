/* ROM 0x0343A4: AI handlers 0x0343A4-0x0343B3 (targets of the weight table 0x033FD0), ending in 0x0337C8 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_0343A4(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0343B0u: goto L_0343B0;
    default: goto L_0343A4;
    }

L_0343A4:
    r->a[0] = 0x0345B0u;                                               /* 0x0343A4 lea.l $345b0.l, a0 */
    push_long(m, r, 0x0343B0u);                                        /* 0x0343AA jsr $34758.l */
    return leave(r, 0x034758u);
L_0343B0:
    return leave(r, 0x0337C8u);                                        /* 0x0343B0 bra.w $337c8 */
}
