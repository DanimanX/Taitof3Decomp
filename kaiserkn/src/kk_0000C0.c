/* ROM 0x0000C0: IRQ4/IRQ5 autovector handler (vectors 0x70 and 0x74): bare RTE, returns from the 68020 format-0 exception frame. */
#include "kk_auto.h"

int Kk_0000C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->sr = rd16(m, sp);                            /* 0x0000C0 rte */
    r->pc = rd32(m, sp + 2u);
    r->a[7] = sp + 8u;
    return 0;
}
