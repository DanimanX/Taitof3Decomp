/* ROM 0x0AEA9E: set the global pickup flag and release the item. */
#include "bb_auto.h"

int Bb_0AEA9E(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[5] + 0x6A64u, 0xFFu);         /* 0x0AEA9E */
    wr32(m, r->a[4], 0u);                     /* 0x0AEAA2 */
    r->a[7] += 4u;                             /* 0x0AEAA4 rts */
    return 0;
}
