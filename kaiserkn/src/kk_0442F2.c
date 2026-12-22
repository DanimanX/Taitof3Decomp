/* ROM 0x0442F2: decrement delay timer at A6+0xE; when it underflows, switch handler to 0x044304 with timer 0xF0 and tail-call Kk_044304. */
#include "kk_auto.h"

int Kk_0442F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t timer = rd16(m, a6 + 0x0Eu);                          /* 0x0442F2 subq.w #$1, $e(a6) */

    wr16(m, a6 + 0x0Eu, (uint16_t)(timer - 1u));
    if (timer >= 1u) {                                             /* 0x0442F6 bcc.b $442e4 */
        r->a[7] += 4u;                                             /* 0x0442E4 rts */
        return 0;
    }

    wr32(m, a6, 0x00044304u);                                      /* 0x0442F8 move.l #$44304,(a6) */
    wr16(m, a6 + 0x0Eu, 0x00F0u);                                  /* 0x0442FE move.w #$f0,$e(a6) */
    return Kk_044304(m, r);
}
