/* ROM 0x0C6CE8: copy the horizontal velocity D1 to the vertical velocity +0x28
 * of the effect A6 (reached by the jump table 0x0C6CDC of 0x0C6BE4). */
#include "bb_auto.h"

int Bb_0C6CE8(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[6] + 0x28u, r->d[1]); /* 0x0C6CE8 move.l d1,$28(a6) */
    r->a[7] += 4u;                     /* 0x0C6CEC rts */
    return 0;
}
