/* ROM 0x001B34: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x001B34: no-op return stub (unused exception/vector slot handler). */
#include "pb_auto.h"

int Pb_001B34(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                  /* 0x001B34 rts */
    return 0;
}
