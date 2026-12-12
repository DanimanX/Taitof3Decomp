/* ROM 0x02949E: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x02949E: bare return (the routine is a single rts, 4E75). */
#include "gl_auto.h"

int Gl_02949E(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;   /* 0x02949E rts */
    return 0;
}
