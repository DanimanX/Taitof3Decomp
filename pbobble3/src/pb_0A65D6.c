/* ROM 0x0A65D6: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0A65D6: no-op return stub (default handler in 0x0A65D8 mode table). */
#include "pb_auto.h"

int Pb_0A65D6(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                  /* 0x0A65D6 rts */
    return 0;
}
