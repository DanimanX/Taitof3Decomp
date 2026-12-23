/* ROM 0x05410E: drop the saved wait word, push task ID 0x0056, and call Kk_000B56. */
#include "kk_auto.h"

int Kk_05410E(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                                 /* 0x05410E addq.l #$2,a7 */
    push_word(m, r, 0x0056u);                      /* 0x054110 move.w #$56,-(a7) */
    push_long(m, r, 0x00054118u);                  /* 0x054114 jsr $b56.w */
    if (Kk_000B56(m, r) < 0) {
        r->pc = 0x00000A86u;                       /* 0x000B94 bra.w $a86 (not run in this copy, not counted here: validated in another file) */
        return 0;
    }
    r->pc = 0x00054118u;                           /* 0x000B8C rts */
    return 0;
}
