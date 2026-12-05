/* ROM 0x000DD4: check the result of the previous step (D0): negative loops
 * back to the wait at 0x000DA6 (no capture reaches it), otherwise set the
 * flag A5-0x326B = 1 and create a task (entry 0x000A4EA0) through Line-A
 * 0xA011 (0x0E9812) with the word arguments 5 and 1. The capture closes at
 * the trap (0x000DF0). */
#include "bb_auto.h"

int Bb_000DD4(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                              /* 0x000DD4 addq.l #$2,a7 */
    if ((int32_t)r->d[0] < 0) {                 /* 0x000DD6 tst.l d0 ; 0x000DD8 bmi.w */
        /* 0x000DA6 wait loop (no capture reaches it yet, not counted) */
        return -1;
    }
    wr8(m, r->a[5] - 0x326Bu, 1u);              /* 0x000DDC move.b #$1,-$326b(a5) */
    push_word(m, r, 5u);                        /* 0x000DE2 move.w #$5,-(a7) */
    push_word(m, r, 1u);                        /* 0x000DE6 move.w #$1,-(a7) */
    push_long(m, r, 0x000A4EA0u);               /* 0x000DEA pea.l $a4ea0 */
    return 0;                                   /* 0x000DF0 dc.w $a011: capture exit */
}
