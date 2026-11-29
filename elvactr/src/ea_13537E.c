/* ROM 0x13537E: the timer-expired tail of the state-7 handler at 0x135376 —
 * advance the state word A5+0x3626 to 8 and clear the countdown word
 * A5+0x3628, so the next dispatch runs the state-8 handler at 0x13538C:
 *
 *   13537E  move.w #8,A5+0x3626
 *   135384  move.w #0,A5+0x3628
 *   13538A  rts
 *
 * No register is touched; only those two Work RAM words.
 * (0x134DC0: the state table holds 0x135376 / 0x13538C, never 0x13537E —
 *  it is only reached by the bgt fall-through of 0x13537E itself.) */
#include "ea_auto.h"

int Ea_13537E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 + 0x3626u, 8u);                     /* 0x13537E move.w #8 */
    wr16(m, a5 + 0x3628u, 0u);                     /* 0x135384 move.w #0 */
    r->a[7] += 4u;                                 /* 0x13538A rts pops the PC */
    return 0;
}
