/* ROM 0x164444: zero the word at A5+0x1C10 (the .w setter of index 0 in the
 * family of one-instruction thunks 0x164404..0x16444C, whose other members
 * store 4,3,2,1,-4,-3,-2,-1), then rts.  No register changes.
 *
 *   164444  move.w  #$0,$1c10(a5)
 *   16444A  rts
 */
#include "ea_auto.h"

int Ea_164444(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[5] + 0x1C10u, 0u);                /* 0x164444 */
    r->a[7] += 4u;                                 /* 0x16444A rts */
    return 0;
}
