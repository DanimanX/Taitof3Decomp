/* ROM 0x0AF23C: set the pickup flag at A5+0x6AA1 and clear the pickup. */
#include "bb_auto.h"

int Bb_0AF23C(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[5] + 0x6AA1u, 1u);            /* 0x0AF23C move.b */
    wr32(m, r->a[4], 0u);                    /* 0x0AF242 clr.l */
    r->a[7] += 4u;                            /* 0x0AF244 rts */
    return 0;
}
