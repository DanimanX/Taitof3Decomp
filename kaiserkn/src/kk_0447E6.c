/* ROM 0x0447E6: viewer handler: step the animation frame backward and return. */
#include "kk_auto.h"

int Kk_0447E6(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0xFFFFFFFFu;                   /* 0x0447E6 moveq #$ff, d0 */
    push_long(m, r, 0x000447ECu);            /* 0x0447E8 jsr $44ad0(pc) */
    if (Kk_044AD0(m, r) < 0) return -1;
    r->a[7] += 4u;                           /* 0x0447EC bra $44786 -> rts */
    return 0;
}
