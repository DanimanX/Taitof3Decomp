/* ROM 0x063C94: clear the object callback/state pointer at (A4). */
#include "pb_auto.h"

int Pb_063C94(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4], 0u);                           /* 0x063C94 clr.l (a4) */
    r->a[7] += 4u;                                  /* 0x063C96 rts */
    return 0;
}
