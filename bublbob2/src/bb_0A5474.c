/* ROM 0x0A5474: entry of the attract-task body right after the call that
 * pushed its 10 bytes of arguments: drop those arguments, push the word 1 and
 * yield the task through Line-A 0xA010 (handler 0x0E9716). The capture's post
 * state is taken at the 0xA010 (0x0A5480 addq.l #$2,a7 resumes later). */
#include "bb_auto.h"

int Bb_0A5474(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 0x0Au;                          /* 0x0A5474 adda.w #$a,a7 */
    push_word(m, r, 1u);                       /* 0x0A5478 move.w #$1,-(a7) */
    /* 0x0A547C dc.w $a010 -> 0x0E9716: task yield; the capture's post state
     * is taken here. */
    return 0;
}
