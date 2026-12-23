/* ROM 0x032AA4: unused CPU step: clear $138(a2) and go back to the choice 0x030FBC. No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

/* go on at another ROM address (branch out of this piece, or a jsr whose return address is already pushed) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_032AA4(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x138u, 0u);                                      /* 0x032AA4 clr.w $138(a2) */
    return leave(r, 0x030FBCu);                                         /* 0x032AA8 bra.w $30fbc */
}
