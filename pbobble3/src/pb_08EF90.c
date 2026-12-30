/* ROM 0x08EF90: re-arm coroutine task pointer (A6) to 0x08EF98. */
#include "pb_auto.h"

int Pb_08EF90(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[6], 0x0008EF98u);                   /* 0x08EF90 move.l #$8ef98, (a6) */
    r->a[7] += 4u;                                  /* 0x08EF96 rts */
    return 0;
}
