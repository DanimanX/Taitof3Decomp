/* ROM 0x0DE0B4: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0DE0B4: do-nothing exit (bare rts right after the 0x0DE0B2 rts). */
#include "bb_auto.h"

int Bb_0DE0B4(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;   /* 0x0DE0B4 rts */
    return 0;
}
