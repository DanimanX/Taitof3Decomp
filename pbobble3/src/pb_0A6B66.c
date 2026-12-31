/* ROM 0x0A6B66: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0A6B66: bare rts (no-op stub called from 0x0AAB18). */
#include "pb_auto.h"

int Pb_0A6B66(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                  /* 0x0A6B66 rts */
    return 0;
}
