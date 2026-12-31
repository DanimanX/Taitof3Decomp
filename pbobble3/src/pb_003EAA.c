/* ROM 0x003EAA: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x003EAA: bare rts (no-op FM command stub after 0x003E92). */
#include "pb_auto.h"

int Pb_003EAA(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                  /* 0x003EAA rts */
    return 0;
}
