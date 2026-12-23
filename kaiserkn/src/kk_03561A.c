/* ROM 0x03561A: unused choice by the weight table 0x035624 (0x0341F4). No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

/* go on at another ROM address (branch out of this piece, or a jsr whose return address is already pushed) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03561A(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[0] = 0x00035624u;                                              /* 0x03561A lea.l $35624.l, a0 */
    return leave(r, 0x0341F4u);                                         /* 0x035620 bra.w $341f4 */
}
