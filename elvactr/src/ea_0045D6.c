/* ROM 0x0045D6: leaf stub - set D0's low word to 0xFFFF and return.
 *
 *   0045D6  30 3C FF FF   move.w  #$FFFF,D0
 *   0045DA  60 04         bra.b   $45E0   (the shared bare rts, SP pops PC)
 *   0045E0  4E 75         rts
 *
 * Only D0's low word and (via the rts) SP change; high word of D0, every
 * other register and all of memory are untouched. */
#include "ea_auto.h"

int Ea_0045D6(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    /* 0x0045D6 move.w #$FFFF,D0 -- .w op touches only the low word */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;

    /* 0x0045DA bra.b $45E0 -> 0x0045E0 rts pops the caller's PC */
    r->a[7] += 4u;

    return 0;
}
