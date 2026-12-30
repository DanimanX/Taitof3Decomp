/* ROM 0x0907DE: clear the routine pointer at A5+0x2FEE and return. */
#include "pb_auto.h"

int Pb_0907DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr32(m, a5 + 0x2FEEu, 0u);                      /* 0x0907DE clr.l $2fee(a5) */
    r->a[7] += 4u;                                  /* 0x0907E2 rts */
    return 0;
}
