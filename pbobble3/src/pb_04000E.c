/* ROM 0x04000E: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x04000E: no-op subroutine (rts). */
#include "pb_auto.h"

int Pb_04000E(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                  /* 0x04000E rts */
    return 0;
}
