/* ROM 0x04E44A: clear slot priority at A2-4, install 0x04E456 callback at A2-0xC, and tail-fall into Kk_04E456 (PRNG step). */
#include "kk_auto.h"

int Kk_04E44A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr16(m, a2 - 4u, 0u);                                          /* 0x04E44A clr.w -$4(a2) */
    wr32(m, a2 - 0x0Cu, 0x0004E456u);                              /* 0x04E44E move.l #$4e456,-$c(a2) */
    return Kk_04E456(m, r);                                        /* 0x04E456 fall-through to Kk_04E456 */
}
