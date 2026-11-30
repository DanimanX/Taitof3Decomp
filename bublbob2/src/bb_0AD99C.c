/* ROM 0x0AD99C: count down the word timer at A4+0x26; when it underflows
 * (was 0) set A4+0x24 = 0x30. */
#include "bb_auto.h"

int Bb_0AD99C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t t = rd16(m, a4 + 0x26u);

    wr16(m, a4 + 0x26u, (uint16_t)(t - 1u));    /* 0x0AD99C subq.w #1,$26(a4) */
    if (t == 0u)                                /* 0x0AD9A0 bcc (borrow only from 0) */
        wr8(m, a4 + 0x24u, 0x30u);              /* 0x0AD9A2 */
    r->a[7] += 4u;                              /* 0x0AD9A8 rts */
    return 0;
}
