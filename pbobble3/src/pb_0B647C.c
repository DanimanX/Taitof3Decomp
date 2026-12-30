/* ROM 0x0B647C: clear 0x41F816 and initialize both high-score tables at 0x41EFF0 and 0x41F040 via Pb_0B6492. */
#include "pb_auto.h"

int Pb_0B647C(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    wr16(m, 0x0041F816u, 0u);                       /* 0x0B647C clr.w $41f816.l */
    r->a[0] = 0x0041EFF0u;                          /* 0x0B6482 lea.l $41eff0.l, a0 */
    push_long(m, r, 0x000B648Cu);                   /* 0x0B6488 bsr.w $b6492 */
    if ((rc = Pb_0B6492(m, r)) < 0) {
        return rc;
    }
    r->a[0] = 0x0041F040u;                          /* 0x0B648C lea.l $41f040.l, a0 */
    return Pb_0B6492(m, r);                         /* 0x0B6492 fall-through (its rts pops caller's PC) */
}
