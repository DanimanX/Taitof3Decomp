/* ROM 0x035140: unused head of 0x035150 with the box record 0x035192. No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

/* go on at another ROM address (branch out of this piece, or a jsr whose return address is already pushed) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_035140(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[0] = 0x00035192u;                                              /* 0x035140 lea.l $35192.l, a0 */
    return leave(r, 0x035150u);                                         /* 0x035146 bra.w $35150 */
}
