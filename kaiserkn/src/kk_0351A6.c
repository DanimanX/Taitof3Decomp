/* ROM 0x0351A6: set D1.w to 0xC0, decrement to 0xBF, clear A2+0x58, call Kk_02A770, and yield 1 frame via 0x02A8A2 (jsr $A86). */
#include "kk_auto.h"

int Kk_0351A6(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w;

    d1w = 0x00C0u;                                                 /* 0x0351A6 move.w #$c0, d1 */
    d1w = (uint16_t)(d1w - 1u);                                    /* 0x0351AA subq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    /* 0x0351AC tst.w d1 ; 0x0351AE beq.w $337c8 (not taken, d1=0x00BF) */
    wr16(m, r->a[2] + 0x58u, 0u);                                  /* 0x0351B2 clr.w $58(a2) */

    push_long(m, r, 0x000351BCu);                                  /* 0x0351B6 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x000351C2u);                                  /* 0x0351BC jsr $2a8a2.l */
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
    /* 0x0351C2 btst.b #$1d, d6 ; 0x0351C6 beq.w $351aa ; 0x0351CA bra.w $337c8 (no capture reaches it yet, not counted) */
}
