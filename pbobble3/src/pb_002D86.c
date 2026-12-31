/* ROM 0x002D86: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x002D86: no-op return stub (case 0 of Pb_002D7E jump table). */
#include "pb_auto.h"

int Pb_002D86(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                  /* 0x002D86 rts */
    return 0;
}
