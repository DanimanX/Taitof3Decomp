/* ROM 0x14345A: decrement counter at A1+0x0C; if it was >1, skip reset; else reset state to 3 and substate to 2 */
#include "ea_auto.h"

int Ea_14345A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint16_t cnt = rd16(m, a1 + 0x0Cu);

    wr16(m, a1 + 0x0Cu, cnt - 1u);          /* 0x14345A subq.w #$1, $c(a1) */

    if (cnt > 1u) {                          /* 0x14345E bgt.w $14346e */
        /* branch taken: skip to rts */
    } else {
        wr16(m, a1 + 0x08u, 3u);            /* 0x143462 move.w #$3, $8(a1) */
        wr16(m, a1 + 0x0Au, 2u);            /* 0x143468 move.w #$2, $a(a1) */
    }

    r->a[7] = r->a[7] + 4u;                 /* the rts pops the caller's PC */
    return 0;
}
