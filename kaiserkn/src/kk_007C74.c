/* ROM 0x007C74: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x007C74: bare rts (4E75), an empty callback. */
#include "kk_auto.h"

int Kk_007C74(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    /* 0x007C74  rts */
    r->a[7] += 4u;
    return 0;
}
