/* ROM 0x00E66C: set A0 to sound table 0x00E6C4 and tail-branch to 0x00E6A0. */
#include "kk_auto.h"

int Kk_00E66C(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x0000E6C4u;                                         /* 0x00E66C lea.l $e6c4(pc),a0 */
    return Kk_00E6A0(m, r);                                        /* 0x00E670 bra.b $e6a0 */
}
