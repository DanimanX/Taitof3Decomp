/* ROM 0x0B9F88: arm the timer word of the object at A4 with 7 frames:
 * word 0x54(A4) = 7. It pairs with 0x0B9F82 (subq.w #1,0x54(A4)): a countdown
 * reload used by the small script/action handlers around 0x0B9F7A.
 *
 *   0B9F88  move.w #$7,$54(a4)
 *   0B9F8E  rts
 *
 * No other byte changes; every register is untouched (0x54(A4) is a word
 * write, so the neighbouring long at +0x50/+0x52 and the word at +0x56 are
 * left alone), and the rts pops the caller's return address (SP + 4). */
#include "ea_auto.h"

int Ea_0B9F88(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4] + 0x54u, 7u);                  /* 0x0B9F88 move.w #$7,$54(a4) */
    r->a[7] += 4u;                                 /* 0x0B9F8E rts */
    return 0;
}
