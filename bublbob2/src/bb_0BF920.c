/* ROM 0x0BF920: discard the palette arguments and restore the saved registers. */
#include "bb_auto.h"

int Bb_0BF920(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 0x10u;                         /* 0x0BF920-0x0BF924 */
    r->d[0] = rd32(m, r->a[7]);               /* 0x0BF972 movem.l */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                            /* 0x0BF976 */
    return 0;
}
