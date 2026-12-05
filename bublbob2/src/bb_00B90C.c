/* ROM 0x00B90C: fragment of a task body: drop the word the Line-A 0xA042 of
 * 0x00B902 left on the stack and suspend the task for one frame through Line-A
 * 0xA010 with delay 3.  The frame-yield handler (0x0E9716) runs outside the
 * captured region; the capture's post state is taken at the trap (0x00B912),
 * and the continuation at 0x00B916 (move.b #$0,A5+0x1FA / jsr 0x0EDD60 ...) is
 * a separate entry.  This fragment only moves SP and pushes one word, so the
 * capture is verified in segment mode (SEG=1: PC and SP are compared); with the
 * plain register comparison a do-nothing function would also pass. */
#include "bb_auto.h"

int Bb_00B90C(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                             /* 0x00B90C addq.l #$2,a7 */
    push_word(m, r, 3u);                       /* 0x00B90E move.w #$3,-(a7) */
    /* 0x00B912 dc.w $a010: one-frame task yield; the capture's post state is
     * taken at this instruction, with the delay word on the stack. */
    r->pc = 0x0000B912u;
    return 0;
}
