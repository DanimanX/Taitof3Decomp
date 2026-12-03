/* ROM 0x0CE81E: clear the phase counters and switch the boss to state 3. */
#include "bb_auto.h"

int Bb_0CE81E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    wr8(m, a6 + 0x70u, 0u);                          /* 0x0CE81E clr.b */
    wr8(m, a6 + 0x74u, 0u);                          /* 0x0CE822 clr.b */
    wr8(m, a6 + 0x6Cu, 3u);                          /* 0x0CE826 move.b */
    r->a[7] += 4u;                                   /* 0x0CE82C rts */
    return 0;
}
