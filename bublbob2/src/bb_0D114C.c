/* ROM 0x0D114C: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0D114C: empty routine: return at once */
#include "bb_auto.h"

int Bb_0D114C(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;   /* 0x0D114C rts */
    return 0;
}
