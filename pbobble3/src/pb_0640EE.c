/* ROM 0x0640EE: clear longword at (A4) to deactivate object. */
#include "pb_auto.h"

int Pb_0640EE(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4], 0u);                           /* 0x0640EE clr.l (a4) */
    r->a[7] += 4u;                                  /* 0x0640F0 rts */
    return 0;
}
