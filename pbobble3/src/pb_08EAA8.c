/* ROM 0x08EAA8: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x08EAA8: bare rts (shared return at end of 0x08EA90). */
#include "pb_auto.h"

int Pb_08EAA8(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                  /* 0x08EAA8 rts */
    return 0;
}
