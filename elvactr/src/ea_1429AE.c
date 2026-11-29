/* ROM 0x1429AE: add value at A4+0x26 to A4+0x1E and increment A4+0x26 by 0x400 */
#include "ea_auto.h"

int Ea_1429AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = rd32(m, a4 + 0x26u);                 /* 0x1429AE move.l $26(a4), d0 */
    wr32(m, a4 + 0x1Eu, rd32(m, a4 + 0x1Eu) + d0);    /* 0x1429B2 add.l d0, $1e(a4) */
    wr32(m, a4 + 0x26u, d0 + 0x400u);                 /* 0x1429B6 addi.l #$400, $26(a4) */
    r->d[0] = d0;                                      /* 0x1429BE rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
