/* ROM 0x0C6CEE: negate the horizontal velocity D1 into the vertical velocity
 * +0x28 of the effect A6 (jump table 0x0C6CDC of 0x0C6BE4). */
#include "bb_auto.h"

int Bb_0C6CEE(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0u - r->d[1];            /* 0x0C6CEE move.l d1,d0 ; 0x0C6CF0 neg.l d0 */
    wr32(m, r->a[6] + 0x28u, r->d[0]); /* 0x0C6CF2 move.l d0,$28(a6) */
    r->a[7] += 4u;                     /* 0x0C6CF6 rts */
    return 0;
}
