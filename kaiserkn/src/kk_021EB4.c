/* ROM 0x021EB4: a lone rts after the bra at 0x021EB0. No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_021EB4(const f3mem_t *m, f3regs_t *r)
{
    return rts(m, r);                                                   /* 0x021EB4 rts */
}
