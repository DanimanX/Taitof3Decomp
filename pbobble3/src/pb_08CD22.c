/* ROM 0x08CD22: load palette setup table base 0x0BA306 into A0 and call Pb_08CD36 (preserving A0). */
#include "pb_auto.h"

int Pb_08CD22(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, r->a[0]);                       /* 0x08CD22 movem.l a0, -(a7) */
    r->a[0] = 0x000BA306u;                          /* 0x08CD26 lea.l $ba306.l, a0 */
    push_long(m, r, 0x0008CD30u);                   /* 0x08CD2C bsr.w $8cd36 */
    if ((rc = Pb_08CD36(m, r)) < 0) {
        return rc;
    }
    r->a[0] = rd32(m, r->a[7]);                     /* 0x08CD30 movem.l (a7)+, a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x08CD34 rts */
    return 0;
}
