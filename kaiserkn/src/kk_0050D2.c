/* ROM 0x0050D2: stop-chain step removing the previous stack slot word, pushing task ID 0x001E, and calling Kk_000B56 (continues at 0x0050DC or yields at 0x000A86). */
#include "kk_auto.h"

int Kk_0050D2(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                                                 /* 0x0050D2 addq.l #$2,a7 */
    push_word(m, r, 0x001Eu);                                      /* 0x0050D4 move.w #$1e,-(a7) */
    push_long(m, r, 0x000050DCu);                                  /* 0x0050D8 jsr $b56.w */
    if (Kk_000B56(m, r) < 0) {
        r->pc = 0x00000A86u;                                       /* 0x000B94 bra.w $a86 (yield) */
        return 0;
    }
    r->pc = 0x000050DCu;                                           /* 0x0050DC next step */
    return 0;
}
