/* ROM 0x08F99C: clear A0 and return. */
#include "pb_auto.h"

int Pb_08F99C(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[0] = 0u;                               /* 0x08F99C suba.l a0, a0 */
    r->a[7] += 4u;                              /* 0x08F99E rts */
    return 0;
}
