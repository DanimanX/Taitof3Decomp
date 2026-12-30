/* ROM 0x08F0F2: re-arm coroutine task pointer (A6) to 0x08F0FA. */
#include "pb_auto.h"

int Pb_08F0F2(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[6], 0x0008F0FAu);                   /* 0x08F0F2 move.l #$8f0fa, (a6) */
    r->a[7] += 4u;                                  /* 0x08F0F8 rts */
    return 0;
}
