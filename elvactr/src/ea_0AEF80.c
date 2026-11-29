/* ROM 0x0AEF80: store the word 2 at A4+0x4E (an object field) and return.
 *
 *   0AEF80  move.w #$2,$4E(A4)
 *   0AEF86  rts
 *
 * Only that one Work RAM word changes; A4 is read, no register is modified
 * except A7, which the rts advances past the return address. */
#include "ea_auto.h"

int Ea_0AEF80(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x4Eu, 2u);                       /* 0x0AEF80 move.w #$2,$4E(A4) */

    r->a[7] = r->a[7] + 4u;                        /* 0x0AEF86 rts */
    return 0;
}
