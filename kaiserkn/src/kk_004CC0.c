/* ROM 0x004CC0: drop the saved wait word, push task ID 0x0057, and call Kk_000B56. */
#include "kk_auto.h"

int Kk_004CC0(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                                 /* 0x004CC0 addq.l #2,a7 */
    push_word(m, r, 0x0057u);                      /* 0x004CC2 move.w #$57,-(a7) */
    push_long(m, r, 0x00004CCAu);                  /* 0x004CC6 jsr $b56.w */
    if (Kk_000B56(m, r) < 0) {
        r->pc = 0x00000A86u;                       /* 0x000B94 bra.w $a86 (not run in this copy, not counted here: validated in another file) */
        return 0;
    }
    r->pc = 0x00004CCAu;                           /* 0x000B8C rts */
    return 0;
}
