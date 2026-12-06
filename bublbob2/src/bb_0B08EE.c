/* ROM 0x0B08EE: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0B08EE: selected-player handler 0 (idle): just the rts of the jsr
 * from 0x0B08DE. No register or memory effect at all. */
#include "bb_auto.h"

int Bb_0B08EE(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                              /* 0x0B08EE rts */
    return 0;
}
