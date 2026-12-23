/* ROM 0x03F560: unused head of 0x03F568: clear $13c9(a5) and $13ca(a5). No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

/* go on at another ROM address (branch out of this piece, or a jsr whose return address is already pushed) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03F560(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[5] + 0x13C9u, 0u);                                      /* 0x03F560 sf.b $13c9(a5) */
    wr8(m, r->a[5] + 0x13CAu, 0u);                                      /* 0x03F564 sf.b $13ca(a5) */
    return leave(r, 0x03F568u);
}
