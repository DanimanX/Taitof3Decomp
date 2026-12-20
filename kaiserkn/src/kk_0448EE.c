/* ROM 0x0448EE: store frame index D1.w into A2+0x16C and reload A2+0x16A from A2+0xCA[D1.w] + 1. */
#include "kk_auto.h"

int Kk_0448EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    uint16_t d0w;

    wr16(m, a2 + 0x016Cu, d1w);                                    /* 0x0448EE move.w d1, $16c(a2) */
    d0w = rd16(m, a2 + 0x00CAu + (uint32_t)(int32_t)(int16_t)d1w * 2u); /* 0x0448F2 move.w $ca(a2, d1.w*2), d0 */
    d0w = (uint16_t)(d0w + 1u);                                    /* 0x0448F8 addq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a2 + 0x016Au, d0w);                                    /* 0x0448FA move.w d0, $16a(a2) */
    r->a[7] += 4u;                                                 /* 0x0448FE rts */
    return 0;
}
