/* ROM 0x00B556: decrement fade-in delay at A6+4; when negative, switch handler to 0x00B568 with index 8 and tail-call Kk_00B568. */
#include "kk_auto.h"

int Kk_00B556(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t cnt = (uint16_t)(rd16(m, a6 + 4u) - 1u);              /* 0x00B556 subq.w #$1, $4(a6) */

    wr16(m, a6 + 4u, cnt);
    if ((int16_t)cnt >= 0) {                                       /* 0x00B55A bpl.b $b554 */
        r->a[7] += 4u;                                             /* 0x00B554 rts */
        return 0;
    }

    wr32(m, a6, 0x0000B568u);                                      /* 0x00B55C move.l #$b568, (a6) */
    wr16(m, a6 + 4u, 8u);                                          /* 0x00B562 move.w #$8, $4(a6) */
    return Kk_00B568(m, r);                                        /* 0x00B568 */
}
