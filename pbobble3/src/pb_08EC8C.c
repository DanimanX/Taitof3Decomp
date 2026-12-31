/* ROM 0x08EC8C: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x08EC8C: shared bare rts at end of re-arm thunk 0x08EC86. */
#include "pb_auto.h"

int Pb_08EC8C(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                  /* 0x08EC8C rts */
    return 0;
}
