/* ROM 0x0535C8: task-body stop-chain step popping the previous word, pushing task ID 0x0003, and calling Kk_000B56 (continues at 0x0535D2 or yields at 0x000A86). */
#include "kk_auto.h"

int Kk_0535C8(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                                                 /* 0x0535C8 addq.l #$2, a7 */
    push_word(m, r, 0x0003u);                                      /* 0x0535CA move.w #$3, -(a7) */
    push_long(m, r, 0x000535D2u);                                  /* 0x0535CE jsr $b56.w */
    if (Kk_000B56(m, r) < 0) {
        r->pc = 0x00000A86u;                                       /* 0x000B94 bra.w $a86 (not run in this copy, not counted here: validated in another file) */
        return 0;
    }
    r->pc = 0x000535D2u;                                           /* 0x000B8C rts -> 0x0535D2 */
    return 0;
}
