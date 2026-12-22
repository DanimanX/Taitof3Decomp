/* ROM 0x02E6AA: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02E6AA(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002E6B4u: goto L_02E6B4;
    default: goto L_02E6AA;
    }

L_02E6AA:
    r->d[0] = set_word(r->d[0], 0x17u);                                /* 0x02E6AA move.w #$17, d0 */
    push_long(m, r, 0x0002E6B4u);                                        /* 0x02E6AE jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02E6B4:
    return leave(r, 0x0002D4D8u);                                        /* 0x02E6B4 bra.w $2d4d8 */
}
