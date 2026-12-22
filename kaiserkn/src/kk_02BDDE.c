/* ROM 0x02BDDE: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02BDDE(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002BDE8u: goto L_02BDE8;
    default: goto L_02BDDE;
    }

L_02BDDE:
    r->d[0] = set_word(r->d[0], 0x17u);                                /* 0x02BDDE move.w #$17, d0 */
    push_long(m, r, 0x0002BDE8u);                                        /* 0x02BDE2 jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02BDE8:
    return leave(r, 0x0002AE64u);                                        /* 0x02BDE8 bra.w $2ae64 */
}
