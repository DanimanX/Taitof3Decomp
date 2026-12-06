/* ROM 0x0C9548: subtract difficulty-table delta (0x0C956A[*(A5+0x6D3C)]) and delta>>2 from A0+0x7A and A0+0x78.
 * Stack: the entry movem.l d0-d2/a0-a2,-(a7) save is written too. */
#include "bb_auto.h"

int Bb_0C9548(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = r->a[0], sp = r->a[7];
    uint16_t d0, d1;

    push_movem(m, r, 0x0707u);                 /* 0x0C9548 movem.l d0-d2/a0-a2,-(a7) */
    d0 = rd16(m, a5 + 0x6D3Cu);                /* 0x0C954C-0x0C954E */
    d1 = rd16(m, 0x000C956Au + (uint32_t)((int32_t)(int16_t)d0 * 2)); /* 0x0C9552 */
    wr16(m, a0 + 0x7Au, (uint16_t)(rd16(m, a0 + 0x7Au) - d1)); /* 0x0C955A */
    d1 >>= 2;                                  /* 0x0C955E */
    wr16(m, a0 + 0x78u, (uint16_t)(rd16(m, a0 + 0x78u) - d1)); /* 0x0C9560 */

    r->a[7] = sp + 4u;                         /* 0x0C9564-0x0C9568 movem.l (a7)+ ; rts */
    return 0;
}
