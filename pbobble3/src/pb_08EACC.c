/* ROM 0x08EACC: re-arm coroutine task pointer (A6) to 0x08EAD4. */
#include "pb_auto.h"

int Pb_08EACC(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[6], 0x0008EAD4u);                   /* 0x08EACC move.l #$8ead4, (a6) */
    r->a[7] += 4u;                                  /* 0x08EAD2 rts */
    return 0;
}
