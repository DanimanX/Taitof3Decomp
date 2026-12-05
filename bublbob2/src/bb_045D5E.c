/* ROM 0x045D5E: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x045D5E: empty routine: return at once */
#include "bb_auto.h"

int Bb_045D5E(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;   /* 0x045D5E rts */
    return 0;
}
