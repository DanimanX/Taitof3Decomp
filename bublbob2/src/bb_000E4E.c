/* ROM 0x000E4E: resume point of the "message" task after the Line-A 0xA011
 * task create at 0x000E4A: pop the two long arguments, push suspend code 1 and
 * yield one frame through Line-A $A010:
 *
 *   000E4E  addq.l #$8,a7 ; move.w #$1,-(a7) ; dc.w $a010
 *
 * PREFIX ONLY: $A010 (handler 0x0E9716) returns to the scheduler; the capture
 * (injected call) stops at the trap 0x000E54, with SP 6 above the entry SP. */
#include "bb_auto.h"

int Bb_000E4E(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 8u;                                     /* 0x000E4E addq.l #$8,a7 */
    push_word(m, r, 1u);                               /* 0x000E50 move.w #$1,-(a7) */
    /* 0x000E54 dc.w $a010 -> 0x0E9716: yield; 0x000E56 resumes one frame later. */
    return 0;
}
