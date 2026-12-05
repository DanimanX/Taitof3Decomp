/* ROM 0x0ABD42: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0ABD42: empty routine: return at once */
#include "bb_auto.h"

int Bb_0ABD42(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;   /* 0x0ABD42 rts */
    return 0;
}
