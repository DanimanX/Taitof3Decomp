/* ROM 0x004612: the "no hit" arm of the query routine that starts at 0x0045E2.
 * It just loads -1 into the low word of D0 and returns:
 *
 *   004612  move.w  #$FFFF,D0     ; .w op: only the low word changes
 *   004616  bra.b   00461A        ; joins the shared rts
 *   00461A  rts
 *
 * Every other register is untouched; A7 pops the caller's return address. */
#include "ea_auto.h"

int Ea_004612(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    (void)m;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0000FFFFu; /* 0x004612 move.w #$FFFF,D0 */
    r->a[7] = sp + 4u;                               /* 0x00461A rts pops the PC */
    return 0;
}
