/* ROM 0x063F1A: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x063F1A: bare rts (unreachable tail of Pb_063ED2 after 0x063F18 bra.b 0x063EE6). */
#include "pb_auto.h"

int Pb_063F1A(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                  /* 0x063F1A rts */
    return 0;
}
