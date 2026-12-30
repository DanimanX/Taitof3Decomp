/* ROM 0x08EA04: re-arm coroutine task pointer (A6) to 0x08EA0C. */
#include "pb_auto.h"

int Pb_08EA04(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[6], 0x0008EA0Cu);                   /* 0x08EA04 move.l #$8ea0c, (a6) */
    r->a[7] += 4u;                                  /* 0x08EA0A rts */
    return 0;
}
