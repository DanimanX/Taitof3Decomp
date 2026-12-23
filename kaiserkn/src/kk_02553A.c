/* ROM 0x02553A: a lone rts after the rts at 0x025538. No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_02553A(const f3mem_t *m, f3regs_t *r)
{
    return rts(m, r);                                                   /* 0x02553A rts */
}
