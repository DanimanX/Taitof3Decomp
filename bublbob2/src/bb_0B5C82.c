/* ROM 0x0B5C82: clear the round-transition flag A5+0x6DC6, load the 0xF0
 * frame delay into A5+0x6DB8 and yield the task for 0x3C frames through
 * Line-A 0xA010 (0x0E9716). The capture closes at the first trap
 * (0x0B5C90), with the delay word on the stack; the second store/yield pair
 * at 0x0B5C94 is not reached by the capture. */
#include "bb_auto.h"

int Bb_0B5C82(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[5] + 0x6DC6u, 0u);              /* 0x0B5C82 move.b #$0,$6dc6(a5) */
    wr16(m, r->a[5] + 0x6DB8u, 0x00F0u);        /* 0x0B5C86 move.w #$f0,$6db8(a5) */
    push_word(m, r, 0x003Cu);                   /* 0x0B5C8C move.w #$3c,-(a7) */
    return 0;                                   /* 0x0B5C90 dc.w $a010: capture exit */
}
