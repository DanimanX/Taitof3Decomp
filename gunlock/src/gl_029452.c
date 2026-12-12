/* ROM 0x029452: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x029452: bare return (the routine is a single rts, 4E75). */
#include "gl_auto.h"

int Gl_029452(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;   /* 0x029452 rts */
    return 0;
}
