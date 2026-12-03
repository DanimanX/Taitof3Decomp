/* ROM 0x0ABB46: set the item state to 0x29. */
#include "bb_auto.h"

int Bb_0ABB46(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[4] + 0x24u, 0x29u);           /* 0x0ABB46 move.b */
    r->a[7] += 4u;                            /* 0x0ABB4C rts */
    return 0;
}
