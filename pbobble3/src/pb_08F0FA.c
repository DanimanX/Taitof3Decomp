/* ROM 0x08F0FA: re-arm coroutine task pointer (A6) to 0x08F102. */
#include "pb_auto.h"

int Pb_08F0FA(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[6], 0x0008F102u);                   /* 0x08F0FA move.l #$8f102, (a6) */
    r->a[7] += 4u;                                  /* 0x08F100 rts */
    return 0;
}
