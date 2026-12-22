/* ROM 0x01661A: action 0x4D of 0x0164E2, after its frame wait */
#include "kk_auto.h"

int Kk_01661A(const f3mem_t *m, f3regs_t *r)
{

    r->d[6] = rd32(m, r->a[7]);                                        /* 0x01661A movem.l (a7)+, d6 */
    r->a[7] += 4u;
    r->pc = 0x01652Au; return 0;                                       /* 0x01661E bra.w $1652a */
}
