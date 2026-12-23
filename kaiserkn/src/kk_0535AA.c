/* ROM 0x0535AA: task-body stop-chain step popping the previous word, pushing task ID 0x003D, and calling Kk_000B56 (continues at 0x0535B4 or yields at 0x000A86). */
#include "kk_auto.h"

int Kk_0535AA(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                                                 /* 0x0535AA addq.l #$2, a7 */
    push_word(m, r, 0x003Du);                                      /* 0x0535AC move.w #$3d, -(a7) */
    push_long(m, r, 0x000535B4u);                                  /* 0x0535B0 jsr $b56.w */
    if (Kk_000B56(m, r) < 0) {
        r->pc = 0x00000A86u;                                       /* 0x000B94 bra.w $a86 (not run in this copy, not counted here: validated in another file) */
        return 0;
    }
    r->pc = 0x000535B4u;                                           /* 0x000B8C rts -> 0x0535B4 */
    return 0;
}
