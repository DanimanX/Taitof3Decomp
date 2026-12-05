/* ROM 0x0A8B36: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0A8B36: empty routine: return at once */
#include "bb_auto.h"

int Bb_0A8B36(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;   /* 0x0A8B36 rts */
    return 0;
}
