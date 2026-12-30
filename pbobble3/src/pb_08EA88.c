/* ROM 0x08EA88: re-arm coroutine task pointer (A6) to 0x08EA90. */
#include "pb_auto.h"

int Pb_08EA88(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[6], 0x0008EA90u);                   /* 0x08EA88 move.l #$8ea90, (a6) */
    r->a[7] += 4u;                                  /* 0x08EA8E rts */
    return 0;
}
