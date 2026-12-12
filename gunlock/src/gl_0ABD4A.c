/* ROM 0x0ABD4A: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0ABD4A: bare return (the routine is a single rts, 4E75). */
#include "gl_auto.h"

int Gl_0ABD4A(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;   /* 0x0ABD4A rts */
    return 0;
}
