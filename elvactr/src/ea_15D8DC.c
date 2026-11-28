/* ROM 0x15D8DC: store 0x22 into the word at A4+0x54 and return */
#include "ea_auto.h"

int Ea_15D8DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x54u, 0x22u);   /* 0x15D8DC move.w #$22, $54(a4) */

    r->a[7] += 4u;                /* 0x15D8E2 rts */
    return 0;
}
