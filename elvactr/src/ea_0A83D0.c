/* ROM 0x0A83D0: set the word at A4+0x4E to 2 */
#include "ea_auto.h"

int Ea_0A83D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    wr16(m, r->a[4] + 0x4Eu, 2u);          /* 0x0A83D0 move.w #$2, $4e(a4) */

    r->a[7] = sp + 4u;                      /* 0x0A83D6 rts */
    return 0;
}
