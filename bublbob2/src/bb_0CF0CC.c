/* ROM 0x0CF0CC: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0CF0CC: empty routine: return at once */
#include "bb_auto.h"

int Bb_0CF0CC(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;   /* 0x0CF0CC rts */
    return 0;
}
