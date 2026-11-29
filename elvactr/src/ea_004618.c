/* ROM 0x004618: a value-returning stub -- "return 0" in D0.w. It clears only
 * the low word of D0 (bit 31..16 and every other register survive) and falls
 * into the shared rts at 0x00461A. The neighbouring entries 0x00460C/0x004610
 * branch to the same rts and 0x004612 loads 0xFFFF into D0.w first, so 0x004618
 * is the "false"/0 arm of a table of constant-returning stubs.
 *
 *   004618  clr.w D0
 *   00461A  rts
 */
#include "ea_auto.h"

int Ea_004618(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    r->d[0] &= 0xFFFF0000u;                        /* 0x004618 clr.w d0 */
    r->a[7] += 4u;                                 /* 0x00461A rts pops the return PC */
    return 0;
}
