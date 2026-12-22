/* ROM 0x034408: AI handlers 0x034408-0x034417 (reached by call 0x03440E), ending in 0x0337C8 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_034408(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x034414u: goto L_034414;
    default: goto L_034408;
    }

L_034408:
    r->a[0] = 0x0345ECu;                                               /* 0x034408 lea.l $345ec.l, a0 */
    push_long(m, r, 0x034414u);                                        /* 0x03440E jsr $346f6.l */
    return leave(r, 0x0346F6u);
L_034414:
    return leave(r, 0x0337C8u);                                        /* 0x034414 bra.w $337c8 */
}
