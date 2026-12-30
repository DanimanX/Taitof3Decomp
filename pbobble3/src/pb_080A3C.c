/* ROM 0x080A3C: tail wrapper calling Pb_002E5C to step palette fade slots. */
#include "pb_auto.h"

int Pb_080A3C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00080A42u);                   /* 0x080A3C jsr $2e5c.l */
    if (Pb_002E5C(m, r) < 0)
        return -1;

    r->a[7] += 4u;                                  /* 0x080A42 rts */
    return 0;
}
