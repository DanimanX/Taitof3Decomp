/* ROM 0x000F50: second entry point of the same attract/boot message-task body
 * as 0x000EFA (it runs after the frame 0x000EFA yields): pop the two long
 * arguments, push suspend code 1 and yield one frame through Line-A $A010:
 *
 *   000F50  addq.l #$8,a7 ; move.w #$1,-(a7) ; dc.w $a010
 *
 * PREFIX ONLY: $A010 (handler 0x0E9716) returns to the scheduler, so 0x000F5A
 * onwards belongs to later frames. The capture stops at the trap (exit PC
 * 0x000F56); SP must end 6 above the entry SP with the word 1 pushed. */
#include "bb_auto.h"

int Bb_000F50(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 8u;                                     /* 0x000F50 addq.l #$8,a7 */
    push_word(m, r, 1u);                               /* 0x000F52 move.w #$1,-(a7) */
    /* 0x000F56 dc.w $a010 -> 0x0E9716: yield; 0x000F5A addq.l #$2,a7 resumes. */
    return 0;
}
