/* ROM 0x0D69A0: clear the enemy's attack latch. */
#include "bb_auto.h"

int Bb_0D69A0(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[6] + 0x6Du, 0u); /* 0x0D69A0 */
    r->a[7] += 4u; /* 0x0D69A6 branches to the RTS at 0x0D6986 */
    return 0;
}
