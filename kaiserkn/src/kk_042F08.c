/* ROM 0x042F08: a lone rts after the jmp at 0x042F04. No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_042F08(const f3mem_t *m, f3regs_t *r)
{
    return rts(m, r);                                                   /* 0x042F08 rts */
}
