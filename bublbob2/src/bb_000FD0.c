/* ROM 0x000FD0: body section of the same message task (entered after the
 * $A011 of 0x000FCC returned): pop the two long arguments, blank the video
 * control long 0x4403BC when the ROM word 0x308 is non-zero (it is zero in
 * gameplay), push suspend code 1 and yield one frame:
 *
 *   000FD0  addq.l #$8,a7
 *   000FD2  tst.w $308.l ; beq 0x000FE4 ; move.l #$0,$4403BC.l
 *   000FE4  move.w #$1,-(a7) ; dc.w $a010
 *
 * PREFIX ONLY: $A010 (handler 0x0E9716) returns to the scheduler, so 0x000FEC
 * onwards is another frame. The capture stops at the trap (exit PC 0x000FE8). */
#include "bb_auto.h"

int Bb_000FD0(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 8u;                                     /* 0x000FD0 addq.l #$8,a7 */
    if (rd16(m, 0x00000308u) != 0u) {                  /* 0x000FD2 tst.w $308.l */
        wr32(m, 0x004403BCu, 0u);                      /* 0x000FDA move.l #$0,$4403bc.l */
    }
    push_word(m, r, 1u);                               /* 0x000FE4 move.w #$1,-(a7) */
    /* 0x000FE8 dc.w $a010 -> 0x0E9716: yield; 0x000FEC addq.l #$2,a7 resumes. */
    return 0;
}
