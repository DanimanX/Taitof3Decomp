/* ROM 0x001382: drop the word argument the caller left on the stack, clear the
 * "message shown" byte A5+0x344, then create the message task (entry 0x01C7AE)
 * through Line-A 0xA011 with the word arguments 0x000C, 1.
 * The capture's post state is taken at the $A011 (0x001396); 0x00139A then
 * drops the 8 argument bytes. */
#include "bb_auto.h"

int Bb_001382(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                             /* 0x001382 addq.l #$2,a7 */
    wr8(m, r->a[5] + 0x344u, 0u);              /* 0x001384 clr.b $344(a5) */
    push_word(m, r, 0x000Cu);                  /* 0x001388 move.w #$c,-(a7) */
    push_word(m, r, 1u);                       /* 0x00138C move.w #$1,-(a7) */
    push_long(m, r, 0x0001C7AEu);              /* 0x001390 pea.l $1c7ae.l */
    /* 0x001396 dc.w $a011 -> 0x0E9812: task create; the capture's post state
     * is taken here. */
    return 0;
}
