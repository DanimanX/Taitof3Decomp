/* ROM 0x000CF8: same shape as 0x000C40 in the next state handler: discard the
 * pushed word argument of the Line-A $A010 call and ask 0x0015D0 whether a
 * game may start. The caller tests D0 against 0xFF at 0x000CFE.
 * Capture: injected call, exit PC 0x000CFE (the instruction after the jsr), so
 * the fragment ends with a7 = entry SP + 2 and does not rts. */
#include "bb_auto.h"

int Bb_000CF8(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                             /* 0x000CF8 addq.l #2,a7 */
    push_long(m, r, 0x000CFEu);                /* 0x000CFA jsr $15d0(pc) */
    if (Bb_0015D0(m, r) < 0)
        return -1;
    /* 0x000CFE: end of the captured fragment - the caller compares D0 with 0xFF */
    return 0;
}
