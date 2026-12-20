/* ROM 0x0447A2: viewer handler: step the animation frame forward and return. */
#include "kk_auto.h"

int Kk_0447A2(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 1u;                            /* 0x0447A2 moveq #$1, d0 */
    push_long(m, r, 0x000447A8u);            /* 0x0447A4 jsr $44ad0(pc) */
    if (Kk_044AD0(m, r) < 0) return -1;
    r->a[7] += 4u;                           /* 0x0447A8 bra $44786 -> rts */
    return 0;
}
