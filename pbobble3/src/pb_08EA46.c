/* ROM 0x08EA46: re-arm coroutine task pointer (A6) to 0x08EA4E. */
#include "pb_auto.h"

int Pb_08EA46(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[6], 0x0008EA4Eu);                   /* 0x08EA46 move.l #$8ea4e, (a6) */
    r->a[7] += 4u;                                  /* 0x08EA4C rts */
    return 0;
}
