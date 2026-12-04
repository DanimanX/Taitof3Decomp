/* ROM 0x0EE27C: discard the descriptor argument and initialize the line RAM
 * control word for the current screen orientation. */
#include "bb_auto.h"

int Bb_0EE27C(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 4u;                                        /* 0x0EE27C */
    if (rd16(m, r->a[5] - 0x8000u) == 0)                    /* 0x0EE27E-0x0EE282 */
        wr16(m, 0x626000u, 0x0800u);                         /* 0x0EE284 */
    else
        wr16(m, 0x6261C2u, 0x0800u);                         /* 0x0EE28E */
    r->a[7] += 4u;                                        /* 0x0EE28C/0x0EE296 */
    return 0;
}
