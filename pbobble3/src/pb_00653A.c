/* ROM 0x00653A: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x00653A: stub handler (immediate rts). */
#include "pb_auto.h"

int Pb_00653A(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                      /* 0x00653A rts */
    return 0;
}
