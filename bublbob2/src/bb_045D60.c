/* ROM 0x045D60: hold timers of the two players' bit-4 inputs (A5-0x791C /
 * A5-0x7908 held, A5-0x791B / A5-0x7907 released): A5+0x21E0/0x21E2 count
 * the frames held (saturating at 0xFFFF, cleared on release), and the flags
 * A5+0x21E8/0x21E9 say whether it has been held for 120 frames. */
#include "bb_auto.h"

static void hold(const f3mem_t *m, f3regs_t *r, uint32_t held, uint32_t rel, uint32_t cnt)
{
    if (rd8(m, held) & 0x10u) {                /* btst #4 ; bne */
        uint16_t d0 = (uint16_t)(rd16(m, cnt) + 1u); /* move.w ; addq.w #1 ; beq */

        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (d0 != 0u)
            wr16(m, cnt, d0);
    } else if (rd8(m, rel) & 0x10u) {
        wr16(m, cnt, 0u);
    }
}

int Bb_045D60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    hold(m, r, a5 - 0x791Cu, a5 - 0x791Bu, a5 + 0x21E0u); /* 0x045D60-0x045D80 */
    hold(m, r, a5 - 0x7908u, a5 - 0x7907u, a5 + 0x21E2u); /* 0x045D84-0x045DA4 */
    wr8(m, a5 + 0x21E8u, ((uint16_t)(rd16(m, a5 + 0x21E0u) - 0x78u) & 0x8000u) ? 0u : 1u); /* 0x045DA8-0x045DB6 */
    wr8(m, a5 + 0x21E9u, ((uint16_t)(rd16(m, a5 + 0x21E2u) - 0x78u) & 0x8000u) ? 0u : 1u); /* 0x045DBC-0x045DCA */
    r->a[7] += 4u;                             /* 0x045DD0 rts */
    return 0;
}
