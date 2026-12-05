/* ROM 0x0D114E: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0D114E: empty routine: return at once */
#include "bb_auto.h"

int Bb_0D114E(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;   /* 0x0D114E rts */
    return 0;
}
