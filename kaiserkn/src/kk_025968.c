/* ROM 0x025968: draw 1x2 digit tile pair at A0 and A0-0x80 using D1+0xC0 | D6, advance A0 -= 2, and set D3 = -1. */
#include "kk_auto.h"

int Kk_025968(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w;

    d1w = (uint16_t)((r->d[1] & 0xFFFFu) + 0x00C0u);               /* 0x025968 addi.w #$c0, d1 */
    d1w |= (uint16_t)(r->d[6] & 0xFFFFu);                          /* 0x02596C or.w d6, d1 */
    wr16(m, r->a[0], d1w);                                         /* 0x02596E move.w d1, (a0) */
    d1w = (uint16_t)(d1w + 0x0010u);                               /* 0x025970 addi.w #$10, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    wr16(m, r->a[0] - 0x80u, d1w);                                 /* 0x025974 move.w d1, -$80(a0) */
    r->a[0] -= 2u;                                                 /* 0x025978 subq.w #$2, a0 */
    r->d[3] = 0xFFFFFFFFu;                                         /* 0x02597A moveq #$ff, d3 */
    r->a[7] += 4u;                                                 /* 0x02597C rts */
    return 0;
}
