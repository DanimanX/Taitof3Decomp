/* ROM 0x090336: queue four 16-color palette fade-out slots with step shift D2=7 via Pb_090340. */
#include "pb_auto.h"

int Pb_090336(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    r->d[2] = set_word(r->d[2], 0x0007u);           /* 0x090336 move.w #$7, d2 */
    push_long(m, r, 0x0009033Eu);                   /* 0x09033A bsr.w $90340 */
    if ((rc = Pb_090340(m, r)) < 0) return rc;

    r->a[7] += 4u;                                  /* 0x09033E rts */
    return 0;
}
