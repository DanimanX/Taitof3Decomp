/* ROM 0x00139A: resume point of the message task after the $A011 at 0x001396
 * (it starts by popping the two long arguments that call pushed), then push
 * suspend code 1 and yield one frame:
 *
 *   00139A  addq.l #$8,a7 ; move.w #$1,-(a7) ; dc.w $a010
 *   0013A4  addq.l #$2,a7       (the handler's resume point)
 *
 * PREFIX ONLY: $A010 (handler 0x0E9716) returns to the scheduler; the visible
 * part is the argument pop and the yield word. The capture stops at the trap. */
#include "bb_auto.h"

int Bb_00139A(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 8u;                                     /* 0x00139A addq.l #$8,a7 */
    push_word(m, r, 1u);                               /* 0x00139C move.w #$1,-(a7) */
    /* 0x0013A0 dc.w $a010 -> 0x0E9716: yield. */
    return 0;
}
