/* ROM 0x0EAC60: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0EAC60: empty routine: return at once */
#include "bb_auto.h"

int Bb_0EAC60(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;   /* 0x0EAC60 rts */
    return 0;
}
