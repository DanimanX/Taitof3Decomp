/* ROM 0x0C6CF8: clear the vertical velocity +0x28 of the effect A6 (jump
 * table 0x0C6CDC of 0x0C6BE4). */
#include "bb_auto.h"

int Bb_0C6CF8(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[6] + 0x28u, 0u); /* 0x0C6CF8 clr.l $28(a6) */
    r->a[7] += 4u;                /* 0x0C6CFC rts */
    return 0;
}
