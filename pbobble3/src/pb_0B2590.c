/* ROM 0x0B2590: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0B2590: bare rts (shared return target from 0x0B2408). */
#include "pb_auto.h"

int Pb_0B2590(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                  /* 0x0B2590 rts */
    return 0;
}
