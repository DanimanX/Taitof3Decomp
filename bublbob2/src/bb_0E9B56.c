/* ROM 0x0E9B56: reset the random number generator seed to 0xAA55AA55. */
#include "bb_auto.h"

int Bb_0E9B56(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[5] - 0x7EE4u, 0xAA55AA55u);       /* 0x0E9B56 */
    r->sr = (uint16_t)((r->sr & ~0x0Fu) | 8u);     /* 0x0E9B56 MOVE sets N and clears ZVC */
    r->a[7] += 4u;                                 /* 0x0E9B5E */
    return 0;
}
