/* ROM 0x094DE2: tail of 0x094DDA — map active P1 (when Z clear on entry) and P2 (when 0x41F85E bit 1 set) characters through table 0x094E08 into 0x41F858/0x41F859. */
#include "pb_auto.h"

int Pb_094DE2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    if ((r->sr & 0x0004u) == 0u) {                  /* 0x094DE2 beq.b $94df0 */
        d0w = rd16(m, a5 + 0x305Eu);                /* 0x094DE4 move.w $305e(a5), d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr8(m, 0x0041F858u, rd8(m, (uint32_t)(0x00094E08 + (int32_t)(int16_t)d0w))); /* 0x094DE8 */
    }

    if ((rd8(m, 0x0041F85Eu) & 0x02u) != 0u) {      /* 0x094DF0..0x094DF8 btst.b #$1, $41f85e.l ; beq.b $94e06 */
        d0w = rd16(m, a5 + 0x3060u);                /* 0x094DFA move.w $3060(a5), d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr8(m, 0x0041F859u, rd8(m, (uint32_t)(0x00094E08 + (int32_t)(int16_t)d0w))); /* 0x094DFE */
    }

    r->a[7] += 4u;                                  /* 0x094E06 rts */
    return 0;
}
