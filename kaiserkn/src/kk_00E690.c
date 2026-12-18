/* ROM 0x00E690: set A0 to sound table 0x00E724 and tail-branch to 0x00E6A0. */
#include "kk_auto.h"

int Kk_00E690(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x0000E724u;                                         /* 0x00E690 lea.l $e724(pc),a0 */
    return Kk_00E6A0(m, r);                                        /* 0x00E694 bra.b $e6a0 */
}
