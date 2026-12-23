/* ROM 0x025F14: task-body stop-chain step popping the previous word, pushing task ID 0x003A, and calling Kk_000B56 (continues at 0x025F1E or yields at 0x000A86). */
#include "kk_auto.h"

int Kk_025F14(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                                                 /* 0x025F14 addq.l #$2, a7 */
    push_word(m, r, 0x003Au);                                      /* 0x025F16 move.w #$3a, -(a7) */
    push_long(m, r, 0x00025F1Eu);                                  /* 0x025F1A jsr $b56.w */
    if (Kk_000B56(m, r) < 0) {
        r->pc = 0x00000A86u;                                       /* 0x000B94 bra.w $a86 (not run in this copy, not counted here: validated in another file) */
        return 0;
    }
    r->pc = 0x00025F1Eu;                                           /* 0x000B8C rts -> 0x025F1E */
    return 0;
}
