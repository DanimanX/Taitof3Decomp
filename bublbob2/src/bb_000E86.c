/* ROM 0x000E86: resume point after the Line-A 0xA041 slot-4 request of
 * 0x000E7E: drop the word argument, and if the slot came back busy (D0 < 0)
 * just push suspend code 1 and yield; otherwise set the "game starting" byte
 * A5-0x326B and the mode word A5-0x3276 = 2 and create task 0x00001268
 * through Line-A 0xA011 with arguments 1, 5.
 * PREFIX ONLY: the capture exits at the $A011 trap (0x000EA6) or, on the busy
 * path, at the $A010 trap (0x000E54). */
#include "bb_auto.h"

int Bb_000E86(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[7] += 2u;                              /* 0x000E86 addq.l #$2,a7 */
    if (r->d[0] & 0x80000000u) {                /* 0x000E88 tst.l d0 ; 0x000E8A bmi.w $e50 */
        push_word(m, r, 1u);                    /* 0x000E50 move.w #$1,-(a7) */
        /* 0x000E54 dc.w $a010 -> 0x0E9716: yield; capture exit. */
        return 0;
    }
    wr8(m, a5 - 0x326Bu, 1u);                   /* 0x000E8E move.b #$1,-$326b(a5) */
    wr16(m, a5 - 0x3276u, 2u);                  /* 0x000E94 move.w #$2,-$3276(a5) */
    push_word(m, r, 5u);                        /* 0x000E9A move.w #$5,-(a7) */
    push_word(m, r, 1u);                        /* 0x000E9E move.w #$1,-(a7) */
    push_long(m, r, 0x00001268u);               /* 0x000EA2 pea.l $1268(pc) */
    /* 0x000EA6 dc.w $a011 -> 0x0E9812: task create; capture exit. */
    return 0;
}
