/* ROM 0x08E876: set object task pointer (A6) to 0x08E87E. */
#include "pb_auto.h"

int Pb_08E876(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[6], 0x0008E87Eu);                  /* 0x08E876 move.l #$8e87e, (a6) */
    r->a[7] += 4u;                                  /* 0x08E87C rts */
    return 0;
}
