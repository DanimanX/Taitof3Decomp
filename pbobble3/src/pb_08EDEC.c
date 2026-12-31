/* ROM 0x08EDEC: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x08EDEC: stub handler (immediate rts). */
#include "pb_auto.h"

int Pb_08EDEC(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                      /* 0x08EDEC rts */
    return 0;
}
