/* ROM 0x15D8EC: write 0x12 to A4+0x54 and return */
#include "ea_auto.h"

int Ea_15D8EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    wr16(m, r->a[4] + 0x54, 0x12);    /* 0x15D8EC move.w #$12, $54(a4) */

    r->a[7] = sp + 4;                 /* 0x15D8F2 rts */
    return 0;
}
