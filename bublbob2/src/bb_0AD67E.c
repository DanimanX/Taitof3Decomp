/* ROM 0x0AD67E: clear the two optional objects and reset the status byte.
 *
 * Fixed (stack check): the move.l a1,-(a7) save at SP-4 and its pop are now
 * written. */
#include "bb_auto.h"

int Bb_0AD67E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sv_a1 = r->a[1];
    uint32_t first, second;

    r->a[7] -= 4u;                            /* 0x0AD67E move.l a1,-(a7) */
    wr32(m, r->a[7], sv_a1);

    first = rd32(m, a5 + 0x6C9Cu);            /* 0x0AD680-0x0AD68A */
    if (first != 0u)
        wr32(m, first, 0u);                  /* 0x0AD68C */
    second = rd32(m, a5 + 0x6CA0u);           /* 0x0AD68E-0x0AD698 */
    if (second != 0u)
        wr32(m, second, 0u);                  /* 0x0AD69A */
    wr8(m, a5 + 0x6CE6u, 0u);                /* 0x0AD69C */

    r->a[1] = sv_a1;                          /* 0x0AD6A0 movea.l (a7)+,a1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                            /* 0x0AD6A2 rts */
    return 0;
}
