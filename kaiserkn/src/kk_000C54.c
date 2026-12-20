/* ROM 0x000C54: drop the word argument left by the jsr $000B56 call and fall through to Kk_000C56. */
#include "kk_auto.h"

int Kk_000C54(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                                                 /* 0x000C54 addq.l #$2,a7 */
    return Kk_000C56(m, r);                                        /* 0x000C56 fallthrough */
}
