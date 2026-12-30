/* ROM 0x099B0A: set state handler pointer (A6) to 0x00099B12. */
#include "pb_auto.h"

int Pb_099B0A(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[6], 0x00099B12u);              /* 0x099B0A move.l #$99b12, (a6) */
    r->a[7] += 4u;                              /* 0x099B10 rts */
    return 0;
}
