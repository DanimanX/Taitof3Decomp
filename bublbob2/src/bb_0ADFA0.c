/* ROM 0x0ADFA0: step A4 (-4, +4) diagonally down-left; when Y >= 0x12C set
 * A5+0x1B4 = 1 and clear (A4). */
#include "bb_auto.h"

int Bb_0ADFA0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    int16_t y = (int16_t)(rd16(m, a4 + 0x0Au) + 4u); /* 0x0ADFA4 */

    wr16(m, a4 + 6u, (uint16_t)(rd16(m, a4 + 6u) - 4u)); /* 0x0ADFA0 subq.w #4,$6(a4) */
    wr16(m, a4 + 0x0Au, (uint16_t)y);
    if (y >= 0x012C) {                          /* 0x0ADFA8 cmpi.w #$12c,$a(a4) ; blt */
        wr16(m, a5 + 0x1B4u, 1u);               /* 0x0ADFB0 move.w #1,$1b4(a5) */
        wr32(m, a4, 0u);                        /* 0x0ADFB6 clr.l (a4) */
    }
    r->a[7] += 4u;                              /* 0x0ADFB8 rts */
    return 0;
}
