/* ROM 0x045DD2: clear the word at A5 + 0x20D4. */
#include "bb_auto.h"

int Bb_045DD2(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[5] + 0x20D4u, 0u); /* 0x045DD2 move.w */
    r->a[7] += 4u;                   /* 0x045DD8 rts */
    return 0;
}
