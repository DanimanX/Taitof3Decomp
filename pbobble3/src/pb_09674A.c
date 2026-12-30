/* ROM 0x09674A: run stage-select state dispatch 0x096756 and WAIT blink overlay 0x096154. */
#include "pb_auto.h"

int Pb_09674A(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x0009674Eu);                   /* 0x09674A bsr.w $96756 */
    if ((rc = Pb_096756(m, r)) < 0) {
        return rc;
    }

    push_long(m, r, 0x00096754u);                   /* 0x09674E jsr $96154.l */
    if ((rc = Pb_096154(m, r)) < 0) {
        return rc;
    }

    r->a[7] += 4u;                                  /* 0x096754 rts */
    return 0;
}
