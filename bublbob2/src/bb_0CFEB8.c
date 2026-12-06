/* ROM 0x0CFEB8: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0CFEB8: state-0 handler of 0x0CFE40: just the rts of the jsr from
 * 0x0CFE46 (immediate return). No register or memory effect at all. */
#include "bb_auto.h"

int Bb_0CFEB8(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                              /* 0x0CFEB8 rts */
    return 0;
}
