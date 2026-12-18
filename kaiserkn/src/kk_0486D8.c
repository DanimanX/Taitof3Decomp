/* ROM 0x0486D8: load A4 from -8(A2) and tail-call Kk_048626. */
#include "kk_auto.h"

int Kk_0486D8(const f3mem_t *m, f3regs_t *r)
{
    r->a[4] = rd32(m, r->a[2] - 8u);                               /* 0x0486D8 movea.l -$8(a2),a4 */
    return Kk_048626(m, r);                                        /* 0x0486DC bra.w $48626 */
}
