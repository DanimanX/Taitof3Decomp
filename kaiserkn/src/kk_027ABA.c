/* ROM 0x027ABA: integrate particle velocity/scale at A6-0x104..A6-0x10E and tail-call Kk_003E3C to enqueue its sprite. */
#include "kk_auto.h"

int Kk_027ABA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    int32_t d0l;
    uint32_t y_pos;
    uint16_t d0w, d2w, d3w, d4_hi;

    d0l = (int32_t)rd32(m, a6 - 0x0104u);                 /* 0x027ABA move.l -$104(a6),d0 */
    y_pos = (uint32_t)(rd32(m, a6 - 0x0108u) + (uint32_t)d0l); /* 0x027ABE add.l d0,-$108(a6) */
    wr32(m, a6 - 0x0108u, y_pos);

    d0l >>= 8;                                            /* 0x027AC2 asr.l #8,d0 */
    wr16(m, a6 - 0x010Eu, (uint16_t)(rd16(m, a6 - 0x010Eu) + (uint16_t)d0l)); /* 0x027AC4 add.w d0,-$10e(a6) */

    d2w = (uint16_t)(0x00A0u - rd16(m, a5 - 0x7ED4u));    /* 0x027AC8..0x027AD0 move.w #$a0,d2 ; sub.w -$7ed4(a5),d2 */
    d3w = (uint16_t)(rd16(m, a6 - 0x0108u) - rd16(m, a5 - 0x7EDCu)); /* 0x027ACC..0x027AD4 move.w -$108(a6),d3 ; sub.w -$7edc(a5),d3 */

    d4_hi = (uint16_t)((rd16(m, a6 - 0x010Eu) & 0xFF00u) | rd8(m, a6 - 0x010Eu)); /* 0x027AD8..0x027ADC move.w/b -$10e(a6),d4 */
    r->d[4] = ((uint32_t)d4_hi << 16) | 0x01FFu;          /* 0x027AE0..0x027AE2 swap d4 ; move.w #$1ff,d4 */
    r->d[5] = set_word(r->d[5], 0x0320u);                 /* 0x027AE6 move.w #$320,d5 */

    d0w = (uint16_t)(((rd16(m, a6 - 0x0110u) >> 3) & 1u) + 0x14B3u); /* 0x027AEA..0x027AF4 */
    r->d[0] = set_word((uint32_t)d0l, d0w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);

    return Kk_003E3C(m, r);                               /* 0x027AF8 jmp $3e3c.l */
}
