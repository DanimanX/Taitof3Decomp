/* ROM 0x0050A0: stop-chain step removing the previous stack slot word, locking task IDs 0x000C and 0x000D via Kk_000B98, then stopping 0x000E via Kk_000B56 (continues at 0x0050BE or yields at 0x000A86). */
#include "kk_auto.h"

int Kk_0050A0(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc != 0x0050A0u) {
        return -1;
    }

    r->a[7] += 2u;                                                 /* 0x0050A0 addq.l #$2, a7 */
    push_word(m, r, 0x000Cu);                                      /* 0x0050A2 move.w #$c, -(a7) */
    push_long(m, r, 0x000050AAu);                                  /* 0x0050A6 jsr $b98.w */
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) < 0) {
        return -1;                                                 /* yield path in 0x000B98 (no capture reaches it yet, not counted) */
    }
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                 /* 0x0050AA addq.l #$2, a7 */
    push_word(m, r, 0x000Du);                                      /* 0x0050AC move.w #$d, -(a7) */
    push_long(m, r, 0x000050B4u);                                  /* 0x0050B0 jsr $b98.w */
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) < 0) {
        return -1;                                                 /* yield path in 0x000B98 (no capture reaches it yet, not counted) */
    }
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                 /* 0x0050B4 addq.l #$2, a7 */
    push_word(m, r, 0x000Eu);                                      /* 0x0050B6 move.w #$e, -(a7) */
    push_long(m, r, 0x000050BEu);                                  /* 0x0050BA jsr $b56.w */
    if (Kk_000B56(m, r) < 0) {
        r->pc = 0x00000A86u;                                       /* 0x000B94 bra.w $a86 (yield) */
        return 0;
    }
    r->pc = 0x000050BEu;                                           /* 0x0050BE next step */
    return 0;
}
