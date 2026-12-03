/* ROM 0x0B1A1A: enter the horizontal state and run the effect's horizontal movement handler. */
#include "bb_auto.h"

int Bb_0B1A1A(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[6] + 0x28u, 1u);   /* 0x0B1A1A */
    return Bb_0B1936(m, r);        /* 0x0B1A20 bra.w */
}
