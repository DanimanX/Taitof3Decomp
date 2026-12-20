/* ROM 0x000C3C: drop the word argument left by the jsr $000B56 call and fall through to Kk_000C3E. */
#include "kk_auto.h"

int Kk_000C3C(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                                                 /* 0x000C3C addq.l #$2,a7 */
    return Kk_000C3E(m, r);                                        /* 0x000C3E fallthrough */
}
