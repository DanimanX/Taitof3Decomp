/* ROM 0x099548: render continue-screen tile block via Pb_099472 and advance state handler A5+0x30D6 to 0x099556. */
#include "pb_auto.h"

int Pb_099548(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x0009954Cu);                   /* 0x099548 bsr.w $99472 */
    if ((rc = Pb_099472(m, r)) < 0) {
        return rc;
    }
    wr32(m, r->a[5] + 0x30D6u, 0x00099556u);        /* 0x09954C move.l #$99556, $30d6(a5) */
    r->a[7] += 4u;                                  /* 0x099554 rts */
    return 0;
}
