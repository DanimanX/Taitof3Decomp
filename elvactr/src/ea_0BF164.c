/* ROM 0x0BF164: (re)arm the object timer at A4+0x70 with 0x258 (600 frames).
 * The sibling entry 0x0BF15C writes 0xFFFF (idle/disabled) to the same field,
 * so this is the "start the 600-frame countdown" half of the pair.
 *
 *   0BF164  move.w #$258,$70(A4)
 *   0BF16A  rts
 *
 * No other register or memory byte changes; the rts pops the return address. */
#include "ea_auto.h"

int Ea_0BF164(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x70u, 0x0258u);                  /* 0x0BF164 */
    r->a[7] += 4u;                                 /* 0x0BF16A rts */
    return 0;
}
