/* ROM 0x001378: message task, "text 0x0C of block pointer 0x1C7AE, then wait
 * 0x3C frames" section: pop the two long arguments, push suspend code 0x3C
 * and yield through Line-A $A010:
 *
 *   001378  addq.l #$8,a7 ; move.w #$3c,-(a7) ; dc.w $a010
 *   001384  clr.b $344(a5)                        (after the wait)
 *
 * PREFIX ONLY: $A010 (handler 0x0E9716) returns to the scheduler, and this one
 * sleeps 60 frames, so only the entry up to the trap is observable. */
#include "bb_auto.h"

int Bb_001378(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 8u;                                     /* 0x001378 addq.l #$8,a7 */
    push_word(m, r, 0x003Cu);                          /* 0x00137A move.w #$3c,-(a7) */
    /* 0x00137E dc.w $a010 -> 0x0E9716: 60-frame wait. */
    return 0;
}
