/* ROM 0x04DCCE: unused: end the stage object A2 (handler 0x047AE0, a lone rts). No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_04DCCE(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[2] - 0xCu, 0x00047AE0u);                               /* 0x04DCCE move.l #$47ae0, -$c(a2) */
    return rts(m, r);                                                   /* 0x04DCD6 rts */
}
