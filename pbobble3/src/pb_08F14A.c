/* ROM 0x08F14A: set state handler pointer (A6) to 0x0008F152. */
#include "pb_auto.h"

int Pb_08F14A(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[6], 0x0008F152u);              /* 0x08F14A move.l #$8f152, (a6) */
    r->a[7] += 4u;                              /* 0x08F150 rts */
    return 0;
}
