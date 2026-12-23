/* ROM 0x00E684: if A2+0x60 is negative return immediately; otherwise set A0 to sound table 0x00E70C and tail-branch to 0x00E6A0. */
#include "kk_auto.h"

int Kk_00E684(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)rd16(m, r->a[2] + 0x60u) < 0) {                    /* 0x00E684..0x00E688 tst.w $60(a2) ; bmi.b $e6c2 */
        /* 0x00E6C2 (not run in this copy, not counted here: validated in another file) */
        r->a[7] += 4u;
        return 0;
    }
    r->a[0] = 0x0000E70Cu;                                         /* 0x00E68A lea.l $e70c(pc),a0 */
    return Kk_00E6A0(m, r);                                        /* 0x00E68E bra.b $e6a0 */
}
