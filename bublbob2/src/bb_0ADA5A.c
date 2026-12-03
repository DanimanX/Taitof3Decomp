/* ROM 0x0ADA5A: advance the animation of the item in A4. */
#include "bb_auto.h"

int Bb_0ADA5A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[4]);                 /* 0x0ADA5A pea (a4) */
    push_long(m, r, 0x000ADA62u);             /* 0x0ADA5C */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                            /* 0x0ADA62 */
    r->a[7] += 4u;                             /* 0x0ADA66 rts */
    return 0;
}
