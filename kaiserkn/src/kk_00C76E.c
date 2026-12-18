/* ROM 0x00C76E: set fighter A2+0x58 state to 3 and branch to input loop 0x00C4DE. */
#include "kk_auto.h"

int Kk_00C76E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr16(m, a2 + 0x58u, 3u);                                       /* 0x00C76E move.w #$3, $58(a2) */
    return 0;                                                      /* 0x00C774 bra.w $c4de (stack untouched) */
}
