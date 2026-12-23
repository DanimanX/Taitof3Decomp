/* ROM 0x04D55C: nops behind the bra at 0x04D558 (0x04D55C-0x04D562) and behind the rts at 0x04D564 (0x04D566-0x04D56A). No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

/* go on at another ROM address (branch out of this piece, or a jsr whose return address is already pushed) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_04D55C(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    switch (r->pc) {
    case 0x04D566u: goto L_04D566;
    default: goto L_04D55C;
    }
L_04D55C:
    (void)m;                                                            /* 0x04D55C nop ; 0x04D55E nop ; 0x04D560 nop ; 0x04D562 nop */
    return leave(r, 0x04D564u);
L_04D566:
    return leave(r, 0x04D56Cu);                                         /* 0x04D566 nop ; 0x04D568 nop ; 0x04D56A nop */
}
