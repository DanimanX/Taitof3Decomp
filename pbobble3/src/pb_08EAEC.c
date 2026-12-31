/* ROM 0x08EAEC: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x08EAEC: bare rts (shared return at end of 0x08EAD4). */
#include "pb_auto.h"

int Pb_08EAEC(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                  /* 0x08EAEC rts */
    return 0;
}
