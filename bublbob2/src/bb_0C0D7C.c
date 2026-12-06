/* ROM 0x0C0D7C: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0C0D7C: enemy handler state 0 (idle): just the rts of the jsr from
 * 0x0C0D62. No register or memory effect at all. */
#include "bb_auto.h"

int Bb_0C0D7C(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                              /* 0x0C0D7C rts */
    return 0;
}
