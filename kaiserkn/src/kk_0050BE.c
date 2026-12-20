/* ROM 0x0050BE: stop-chain step removing the previous stack slot word, pushing task ID 0x0010, and calling Kk_000B56 (continues at 0x0050C8 or yields at 0x000A86). */
#include "kk_auto.h"

int Kk_0050BE(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                                                 /* 0x0050BE addq.l #$2,a7 */
    push_word(m, r, 0x0010u);                                      /* 0x0050C0 move.w #$10,-(a7) */
    push_long(m, r, 0x000050C8u);                                  /* 0x0050C4 jsr $b56.w */
    if (Kk_000B56(m, r) < 0) {
        r->pc = 0x00000A86u;                                       /* 0x000B94 bra.w $a86 (yield) */
        return 0;
    }
    r->pc = 0x000050C8u;                                           /* 0x0050C8 next step */
    return 0;
}
