/* ROM 0x14751C: same sprite-attribute push as 0x1474D0 but for the queue at
 * A5+0x1D08, guarded by the counter at A5+0x1CF4. */
#include "ea_auto.h"

int Ea_14751C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t d1 = (uint16_t)r->d[1];
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d4 = (uint16_t)r->d[4];
    uint32_t a0;

    if (rd16(m, a5 + 0x1CF4u) != 0u) {          /* 0x14751C tst.w ; 0x147520 beq */
        a0 = rd32(m, a5 + 0x1D08u);             /* 0x147522 */
        a0 -= 2u; wr16(m, a0, 0u);              /* 0x147526 */
        a0 -= 2u; wr16(m, a0, 0u);              /* 0x147528 */
        a0 -= 2u; wr16(m, a0, 0x0080u);         /* 0x14752A */
        a0 -= 2u; wr16(m, a0, d1);              /* 0x14752E */
        a0 -= 2u; wr16(m, a0, d0);              /* 0x147530 */
        a0 -= 2u; wr16(m, a0, d4);              /* 0x147532 */
        a0 -= 2u; wr16(m, a0, d4);              /* 0x147534 */
        a0 -= 4u; wr32(m, a0, r->d[6]);         /* 0x147536 */
        wr16(m, a5 + 0x1CF4u,                  /* 0x147538 subq.w #1,$1cf4(a5) */
             (uint16_t)(rd16(m, a5 + 0x1CF4u) - 1u));
        wr32(m, a5 + 0x1D08u, a0);              /* 0x14753C */
        r->a[0] = a0;
    }
    r->a[7] = sp + 4u;                          /* 0x147540 rts */
    return 0;
}
