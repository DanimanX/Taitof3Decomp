/* ROM 0x0447BE: viewer handler: decrement frame index A2+0x16C (if non-zero) and reload A2+0x16A from A2+0xCA[idx]+1. */
#include "kk_auto.h"

int Kk_0447BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d1w = rd16(m, a2 + 0x16Cu);                           /* 0x0447BE move.w $16c(a2), d1 */
    uint16_t d0w;

    if (d1w != 0u) {                                               /* 0x0447C2 beq.w $448ee */
        d1w = (uint16_t)(d1w - 1u);                                /* 0x0447C6 subq.w #$1, d1 */
    }
    r->d[1] = set_word(r->d[1], d1w);

    /* 0x0447C8 bra.w $448ee */
    wr16(m, a2 + 0x16Cu, d1w);                                     /* 0x0448EE move.w d1, $16c(a2) */
    d0w = rd16(m, a2 + 0x00CAu + (uint32_t)(int32_t)(int16_t)d1w * 2u); /* 0x0448F2 move.w $ca(a2, d1.w*2), d0 */
    d0w = (uint16_t)(d0w + 1u);                                    /* 0x0448F8 addq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a2 + 0x16Au, d0w);                                     /* 0x0448FA move.w d0, $16a(a2) */
    r->a[7] += 4u;                                                 /* 0x0448FE rts */
    return 0;
}
