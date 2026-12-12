/* ROM 0x01972E: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x01972E: bare return (the routine is a single rts, 4E75). */
#include "gl_auto.h"

int Gl_01972E(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;   /* 0x01972E rts */
    return 0;
}
