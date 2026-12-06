/* ROM 0x0CEFA6: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0CEFA6: do-nothing exit of the 0x0CEF2E dispatch table (bare rts). */
#include "bb_auto.h"

int Bb_0CEFA6(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;   /* 0x0CEFA6 rts */
    return 0;
}
