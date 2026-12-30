/* ROM 0x08EDEE: re-arm coroutine task pointer (A6) to 0x08EDF6. */
#include "pb_auto.h"

int Pb_08EDEE(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[6], 0x0008EDF6u);                   /* 0x08EDEE move.l #$8edf6, (a6) */
    r->a[7] += 4u;                                  /* 0x08EDF4 rts */
    return 0;
}
