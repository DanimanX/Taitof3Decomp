/* ROM 0x147542: same sprite-attribute push as 0x1474D0 but for the queue at
 * A5+0x1D0C, guarded by the counter at A5+0x1CF6. */
#include "ea_auto.h"

int Ea_147542(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t d1 = (uint16_t)r->d[1];
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d4 = (uint16_t)r->d[4];
    uint32_t a0;

    if (rd16(m, a5 + 0x1CF6u) != 0u) {          /* 0x147542 tst.w ; 0x147546 beq */
        a0 = rd32(m, a5 + 0x1D0Cu);             /* 0x147548 */
        a0 -= 2u; wr16(m, a0, 0u);              /* 0x14754C */
        a0 -= 2u; wr16(m, a0, 0u);              /* 0x14754E */
        a0 -= 2u; wr16(m, a0, 0x0080u);         /* 0x147550 */
        a0 -= 2u; wr16(m, a0, d1);              /* 0x147554 */
        a0 -= 2u; wr16(m, a0, d0);              /* 0x147556 */
        a0 -= 2u; wr16(m, a0, d4);              /* 0x147558 */
        a0 -= 2u; wr16(m, a0, d4);              /* 0x14755A */
        a0 -= 4u; wr32(m, a0, r->d[6]);         /* 0x14755C */
        wr16(m, a5 + 0x1CF6u,                  /* 0x14755E subq.w #1,$1cf6(a5) */
             (uint16_t)(rd16(m, a5 + 0x1CF6u) - 1u));
        wr32(m, a5 + 0x1D0Cu, a0);              /* 0x147562 */
        r->a[0] = a0;
    }
    r->a[7] = sp + 4u;                          /* 0x147566 rts */
    return 0;
}
