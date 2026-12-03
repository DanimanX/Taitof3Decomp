/* ROM 0x0AF22E: set the pickup flag at A5+0x6CF1 to 9 and clear the pickup. */
#include "bb_auto.h"

int Bb_0AF22E(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[5] + 0x6CF1u, 9u);            /* 0x0AF22E move.b */
    wr32(m, r->a[4], 0u);                    /* 0x0AF234 clr.l */
    r->a[7] += 4u;                           /* 0x0AF236 rts */
    return 0;
}
