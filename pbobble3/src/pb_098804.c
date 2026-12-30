/* ROM 0x098804: if A5+0x30CA is nonzero, call that join-in state handler and blink WAIT via Pb_096154. */
#include "pb_auto.h"

int Pb_098804(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = rd32(m, r->a[5] + 0x30CAu);       /* 0x098804 move.l $30ca(a5), d0 */
    int rc;

    r->d[0] = d0;
    if (d0 == 0u) {                                 /* 0x098808 beq.w $98816 */
        r->a[7] += 4u;                              /* 0x098816 rts */
        return 0;
    }

    r->a[0] = d0;                                   /* 0x09880C movea.l d0, a0 */
    push_long(m, r, 0x00098810u);                   /* 0x09880E jsr (a0) */
    switch (d0) {
    case 0x00098818u:
        if ((rc = Pb_098818(m, r)) < 0) return rc;
        break;
    case 0x0009887Cu:
        if ((rc = Pb_09887C(m, r)) < 0) return rc;
        break;
    case 0x00098898u:
        if ((rc = Pb_098898(m, r)) < 0) return rc;
        break;
    case 0x00098902u:
        if ((rc = Pb_098902(m, r)) < 0) return rc;
        break;
    default:
        return -1;
    }

    push_long(m, r, 0x00098816u);                   /* 0x098810 jsr $96154.l */
    if ((rc = Pb_096154(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x098816 rts */
    return 0;
}
