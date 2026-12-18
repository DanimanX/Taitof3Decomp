/* ROM 0x000306: decode bits 4..2 of A5+0x3156 to set A5-0x7EF5 and table byte A5+0x1399. */
#include "kk_auto.h"

int Kk_000306(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = (uint16_t)(rd16(m, a5 + 0x3156u) & 0x001Cu); /* 0x000306..0x00030A */
    uint16_t idx;

    wr8(m, a5 - 0x7EF5u, (d0w == 4u) ? 0xFFu : 0x00u);            /* 0x00030E..0x000312 cmpi/seq */
    idx = (uint16_t)((d0w >> 2) | (d0w << 14));                   /* 0x000316 ror.w #$2,d0 */
    r->d[0] = set_word(r->d[0], idx);
    wr8(m, a5 + 0x1399u, rd8(m, 0x0002FEu + (uint32_t)(int16_t)idx)); /* 0x000318 move.b $2fe(pc,d0.w),$1399(a5) */

    r->a[7] += 4u;                                                /* 0x00031E rts */
    return 0;
}
