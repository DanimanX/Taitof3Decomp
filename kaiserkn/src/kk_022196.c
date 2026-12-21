/* ROM 0x022196: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x022196: bare rts (4E75), an empty callback. */
#include "kk_auto.h"

int Kk_022196(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    /* 0x022196  rts */
    r->a[7] += 4u;
    return 0;
}
