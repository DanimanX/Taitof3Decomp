/* ROM 0x0D1028: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0D1028: empty routine: return at once */
#include "bb_auto.h"

int Bb_0D1028(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;   /* 0x0D1028 rts */
    return 0;
}
