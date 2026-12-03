/* ROM 0x0B1A0E: reset the effect's reversal count and state, then run its drop handler. */
#include "bb_auto.h"

int Bb_0B1A0E(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[6] + 0x27u, 0u);   /* 0x0B1A0E */
    wr8(m, r->a[6] + 0x28u, 0u);   /* 0x0B1A12 */
    return Bb_0B183E(m, r);        /* 0x0B1A16 bra.w */
}
