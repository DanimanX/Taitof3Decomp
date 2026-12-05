/* ROM 0x00CF46: task yield tail of the palette-copy sequence — drop the 16
 * argument bytes of the 0xA01F copy, push the one-frame delay word and
 * suspend the task with Line-A 0xA010 (0x0E9716). The capture's post state is
 * taken at the trap, so the draft stops there. */
#include "bb_auto.h"

int Bb_00CF46(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 0x10u;                          /* 0x00CF46 adda.w #$10,a7 */
    push_word(m, r, 1u);                       /* 0x00CF4A move.w #$1,-(a7) */
    /* 0x00CF4E dc.w $a010: suspend the task for one frame; the capture's post
     * state is taken at this instruction. */
    return 0;
}
