/* ROM 0x000F04: same shape as 0x000C40 in the continue/next-stage handler
 * (the 0xFF path calls 0x0B6692): discard the pushed word argument of the
 * Line-A $A010 call and ask 0x0015D0 whether a game may start. The caller
 * tests D0 against 0xFF at 0x000F0A.
 * Capture: injected call, exit PC 0x000F0A (the instruction after the jsr), so
 * the fragment ends with a7 = entry SP + 2 and does not rts. */
#include "bb_auto.h"

int Bb_000F04(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                             /* 0x000F04 addq.l #2,a7 */
    push_long(m, r, 0x000F0Au);                /* 0x000F06 jsr $15d0(pc) */
    if (Bb_0015D0(m, r) < 0)
        return -1;
    /* 0x000F0A: end of the captured fragment - the caller compares D0 with 0xFF */
    return 0;
}
