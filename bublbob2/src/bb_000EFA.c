/* ROM 0x000EFA: task-body entry of the attract/boot message task: it pops the
 * two longs the starter left on its stack, pushes the suspend code 1 and
 * yields one frame through Line-A $A010:
 *
 *   000EFA  addq.l #$8,a7 ; move.w #$1,-(a7) ; dc.w $a010
 *
 * PREFIX ONLY: $A010 (handler 0x0E9716) hands the task back to the scheduler
 * (0x0E9616), so the rest of the body (0x000F04 onwards) only runs on a later
 * frame that no capture can observe inside one call. The capture stops at the
 * trap and so does this translation (the harness compares the state at
 * 0x000F00): SP must end 6 above the entry SP, with the pushed word 1. */
#include "bb_auto.h"

int Bb_000EFA(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 8u;                                     /* 0x000EFA addq.l #$8,a7 */
    push_word(m, r, 1u);                               /* 0x000EFC move.w #$1,-(a7) */
    /* 0x000F00 dc.w $a010 -> 0x0E9716: yield; 0x000F04 addq.l #$2,a7 is the
     * handler's resume point, reached one frame later. */
    return 0;
}
