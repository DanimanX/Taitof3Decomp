/* ROM 0x000A82: fragment of the boot/attract task block: drop the two long
 * arguments the task was entered with and request a one-frame suspend through
 * Line-A 0xA010 (handler 0x0E9716). The task resumes at 0x000A8A with the body already translated as Bb_000A8C (entry 0x000A8C: addq.l #2,a7 ; jsr $15d0).
 *
 * PREFIX ONLY: the $A010 at 0x000A88 hands the frame to the scheduler, so any
 * exit past it is several frame ticks after the entry and the harness drops the
 * pair as VBlank-interrupted. Only these two instructions are captured. */
#include "bb_auto.h"

int Bb_000A82(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 8u;                              /* 0x000A82 addq.l #$8,a7 */
    push_word(m, r, 1u);                        /* 0x000A84 move.w #$1,-(a7) */
    /* 0x000A88 dc.w $a010 -> 0x0E9716: yield; capture exit. */
    return 0;
}
