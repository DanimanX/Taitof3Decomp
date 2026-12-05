/* ROM 0x000DA4: resume point of the boot/attract "message" task right after the
 * Line-A 0xA011 task create at 0x000DA0: it pops the two long arguments that
 * call pushed, then pushes suspend code 1 and yields one frame through Line-A
 * $A010:
 *
 *   000DA4  addq.l #$8,a7 ; move.w #$1,-(a7) ; dc.w $a010
 *
 * PREFIX ONLY: $A010 (handler 0x0E9716) hands the task back to the scheduler,
 * so nothing past the trap runs inside this call. The capture (injected call)
 * stops at 0x000DAA and the harness compares that state: SP ends 6 above the
 * entry SP with the pushed word 1. */
#include "bb_auto.h"

int Bb_000DA4(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 8u;                                     /* 0x000DA4 addq.l #$8,a7 */
    push_word(m, r, 1u);                               /* 0x000DA6 move.w #$1,-(a7) */
    /* 0x000DAA dc.w $a010 -> 0x0E9716: yield; 0x000DAC addq.l #$2,a7 is the
     * handler's resume point, reached one frame later. */
    return 0;
}
