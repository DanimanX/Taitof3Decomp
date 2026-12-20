/* ROM 0x0050DC: stop-chain step removing the previous stack slot word, pushing task ID 0x0028, and calling Kk_000B56 (continues at 0x0050E6 or yields at 0x000A86). */
#include "kk_auto.h"

int Kk_0050DC(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                                                 /* 0x0050DC addq.l #$2,a7 */
    push_word(m, r, 0x0028u);                                      /* 0x0050DE move.w #$28,-(a7) */
    push_long(m, r, 0x000050E6u);                                  /* 0x0050E2 jsr $b56.w */
    if (Kk_000B56(m, r) < 0) {
        r->pc = 0x00000A86u;                                       /* 0x000B94 bra.w $a86 (yield) */
        return 0;
    }
    r->pc = 0x000050E6u;                                           /* 0x0050E6 next step */
    return 0;
}
