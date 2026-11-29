/* ROM 0x0C76DC: empty both secondary object lists by storing -1 (0xFFFF) in
 * their head indices at A5+0x1CAE and A5+0x1CB2.  Called once per frame from
 * 0x0C570C, right after the two lists are rebuilt; no other register changes. */
#include "ea_auto.h"

int Ea_0C76DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 + 0x1CAEu, 0xFFFFu);                /* 0x0C76DC move.w #$ffff,$1cae(a5) */
    wr16(m, a5 + 0x1CB2u, 0xFFFFu);                /* 0x0C76E2 move.w #$ffff,$1cb2(a5) */

    r->a[7] += 4u;                                 /* 0x0C76E8 rts (pops the return PC) */
    return 0;
}
