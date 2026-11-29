/* ROM 0x1590AC: decrement the 16-bit counter at A5+0x1C10 (0x409C10) by one
 * and return; no other memory or register changes.
 *
 *   1590AC  subi.w   #$1,$1c10(a5)
 *   1590B2  rts
 *
 * A5 = 0x408000, so d16(A5) 0x1C10 is 0x409C10.  Only the low word there
 * changes; D0-D7/A0-A6 are untouched (confirmed by the captured pre/post
 * frames, SP + 4 for the popped return address).  The flags set by subi.w are
 * dead: the routine falls straight into rts. */
#include "ea_auto.h"

int Ea_1590AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    /* 0x1590AC subi.w #$1,0x1C10(A5) */
    wr16(m, a5 + 0x1C10u, (uint16_t)(rd16(m, a5 + 0x1C10u) - 1u));

    /* 0x1590B2 rts */
    r->a[7] = sp + 4u;
    return 0;
}
