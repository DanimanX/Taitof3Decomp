/* ROM 0x0011B2: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0011B2: bare rts (4E75), an empty callback. */
#include "kk_auto.h"

int Kk_0011B2(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    /* 0x0011B2  rts */
    r->a[7] += 4u;
    return 0;
}
