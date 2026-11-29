/* ROM 0x16A792: re-arm the object record at A4 by storing the next task
 * entry 0x3702A into its handler field at +0xF2:
 *
 *   16A792  move.l #$3702a, $f2(a4)
 *   16A79A  rts
 *
 * Plain thunk: no branches, no other register changes; the rts pops the
 * caller's return address. */
#include "ea_auto.h"

int Ea_16A792(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 0x0F2u, 0x0003702Au);        /* 0x16A792 */
    r->a[7] += 4u;                                 /* 0x16A79A rts */
    return 0;
}
