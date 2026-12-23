/* ROM 0x0540F0: drop the saved wait word, push task ID 0x003B, and call Kk_000B56. */
#include "kk_auto.h"

int Kk_0540F0(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                                 /* 0x0540F0 addq.l #$2,a7 */
    push_word(m, r, 0x003Bu);                      /* 0x0540F2 move.w #$3b,-(a7) */
    push_long(m, r, 0x000540FAu);                  /* 0x0540F6 jsr $b56.w */
    if (Kk_000B56(m, r) < 0) {
        r->pc = 0x00000A86u;                       /* 0x000B94 bra.w $a86 (not run in this copy, not counted here: validated in another file) */
        return 0;
    }
    r->pc = 0x000540FAu;                           /* 0x000B8C rts */
    return 0;
}
