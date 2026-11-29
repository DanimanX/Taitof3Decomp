/* ROM 0x1351FE: set the word field at A5+0x3626 to 5 and the word at
 * A5+0x3628 to 0 (A5 = 0x408000, so 0x40B626 and 0x40B628):
 *
 *   1351FE  move.w #$5,$3626(a5)
 *   135204  move.w #$0,$3628(a5)
 *   13520A  rts
 *
 * No register is touched; only those two Work RAM words change. */
#include "ea_auto.h"

int Ea_1351FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 + 0x3626u, 5u);                     /* 0x1351FE move.w #$5,$3626(a5) */
    wr16(m, a5 + 0x3628u, 0u);                     /* 0x135204 move.w #$0,$3628(a5) */
    r->a[7] += 4u;                                 /* 0x13520A rts */
    return 0;
}
