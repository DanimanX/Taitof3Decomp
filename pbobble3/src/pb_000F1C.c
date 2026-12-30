/* ROM 0x000F1C: spurious interrupt / default exception handler (rte). */
#include "pb_auto.h"

int Pb_000F1C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->sr = rd16(m, sp);                            /* 0x000F1C rte */
    r->pc = rd32(m, sp + 2u);
    r->a[7] = sp + 8u;
    return 0;
}
