/* ROM 0x0E9740: set the task scheduler's rate and reset its accumulator. */
#include "bb_auto.h"

int Bb_0E9740(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 - 0x7ED4u, rd16(m, r->a[6] + 12u)); /* 0x0E9740 */
    wr16(m, a5 - 0x7ED6u, 0u);                /* 0x0E9746 clr.w */
    r->sr = (uint16_t)((r->sr & ~0x0Fu) | 4u);
    r->a[7] += 4u;                            /* 0x0E974A rts */
    return 0;
}
