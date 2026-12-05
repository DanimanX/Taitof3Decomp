/* ROM 0x0007CA: drop the 8 argument bytes the caller left, then (when the word
 * at absolute 0x00000308 is non-zero, which never happens: it is the ROM word
 * 0x0000) clear the 0x4403BC long, and yield the task through Line-A 0xA010
 * with the argument 1. The capture's post state is taken at the $A010
 * (0x0007E2); 0x0007E6 then pops the word and repeats the 0x308 test. */
#include "bb_auto.h"

int Bb_0007CA(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 8u;                             /* 0x0007CA addq.l #$8,a7 */
    if (rd16(m, 0x00000308u) != 0u)            /* 0x0007CC tst.w $308.l ; beq 0x0007DE */
        wr32(m, 0x004403BCu, 0u);              /* 0x0007D4 move.l #$0,$4403bc.l */
    push_word(m, r, 1u);                       /* 0x0007DE move.w #$1,-(a7) */
    /* 0x0007E2 dc.w $a010 -> 0x0E9716: task yield; the capture's post state is
     * taken here. */
    return 0;
}
