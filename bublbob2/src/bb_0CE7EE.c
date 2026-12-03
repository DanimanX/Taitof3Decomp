/* ROM 0x0CE7EE: advance the boss substep. */
#include "bb_auto.h"

int Bb_0CE7EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t substep = r->a[6] + 0x74u;

    wr8(m, substep, (uint8_t)(rd8(m, substep) + 1u));   /* 0x0CE7EE addq.b */
    r->a[7] += 4u;                                    /* 0x0CE7F2 rts */
    return 0;
}
