/* ROM 0x0704AA: sample byte at 1/2x scale from table A0 using coordinates (D2.w, D3.w) and negate into D0.b. */
#include "kk_auto.h"

int Kk_0704AA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2w = (uint16_t)((r->d[2] & 0xFFFFu) + 2u);           /* 0x0704AA addq.w #$2,d2 */
    uint16_t d3w = (uint16_t)((r->d[3] & 0xFFFFu) + 2u);           /* 0x0704AC addq.w #$2,d3 */
    uint32_t addr;
    uint8_t d0b;

    d3w = (uint16_t)((d3w << 5) & 0xFF80u);                        /* 0x0704AE..0x0704B0 */
    d2w = (uint16_t)((d2w >> 1) & 0xFFFEu);                        /* 0x0704B4..0x0704B6 */
    d2w = (uint16_t)(d2w + d3w);                                   /* 0x0704BA add.w d3,d2 */

    addr = r->a[0] + (uint32_t)(int32_t)(int16_t)d2w;              /* 0x0704BC move.b (a0,d2.w),d0 */
    d0b = (uint8_t)(0u - rd8(m, addr));                            /* 0x0704C0 neg.b d0 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->a[7] += 4u;                                                 /* 0x0704C2 rts */
    return 0;
}
