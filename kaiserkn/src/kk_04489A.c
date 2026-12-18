/* ROM 0x04489A: if A2+0xCC[idx]-1 > A2+0xCA[idx] (signed), decrement A2+0xCC[idx..A2+0x16E] and reset A2+0x16A = A2+0xCA[idx]+1. */
#include "kk_auto.h"

int Kk_04489A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d1w = rd16(m, a2 + 0x16Cu);                           /* 0x04489A move.w $16c(a2),d1 */
    uint32_t idx1 = (uint32_t)(int32_t)(int16_t)d1w * 2u;
    uint16_t d0w = (uint16_t)(rd16(m, a2 + 0xCCu + idx1) - 1u);    /* 0x04489E..0x0448A4 move.w $cc(a2,d1.w*2),d0 ; subq.w #1,d0 */
    uint16_t minw = rd16(m, a2 + 0xCAu + idx1);
    uint16_t max_idx;

    r->d[1] = set_word(r->d[1], d1w);
    if ((int16_t)d0w <= (int16_t)minw) {                           /* 0x0448A6..0x0448AC cmp.w $ca(a2,d1.w*2),d0 ; ble.w $44786 */
        r->d[0] = set_word(r->d[0], d0w);
        r->a[7] += 4u;                                             /* 0x044786 rts */
        return 0;
    }

    d0w = d1w;                                                     /* 0x0448B0 move.w d1,d0 */
    max_idx = rd16(m, a2 + 0x16Eu);
    do {
        uint32_t off = a2 + 0xCCu + (uint32_t)(int32_t)(int16_t)d0w * 2u;
        wr16(m, off, (uint16_t)(rd16(m, off) - 1u));               /* 0x0448B2 subq.w #1,$cc(a2,d0.w*2) */
        d0w = (uint16_t)(d0w + 1u);                                /* 0x0448B8 addq.w #1,d0 */
    } while (d0w <= max_idx);                                      /* 0x0448BA..0x0448BE cmp.w $16e(a2),d0 ; bls.b $448b2 */

    wr16(m, a2 + 0x16Cu, d1w);                                     /* 0x0448EE move.w d1,$16c(a2) */
    d0w = (uint16_t)(minw + 1u);                                   /* 0x0448F2..0x0448F8 move.w $ca(a2,d1.w*2),d0 ; addq.w #1,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a2 + 0x16Au, d0w);                                     /* 0x0448FA move.w d0,$16a(a2) */
    r->a[7] += 4u;                                                 /* 0x0448FE rts */
    return 0;
}
