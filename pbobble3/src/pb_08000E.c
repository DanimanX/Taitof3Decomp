/* ROM 0x08000E: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x08000E: no-op return stub (default object/level callback). */
#include "pb_auto.h"

int Pb_08000E(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                  /* 0x08000E rts */
    return 0;
}
