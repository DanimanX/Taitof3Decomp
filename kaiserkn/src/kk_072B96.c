/* ROM 0x072B96: unpack 32-bit fade/RGB tint D0 (alpha=bits 31..24, B=23..16, G=15..8, R=7..0) into palette gain D2.w and RGB biases D3.w/D4.w/D5.w. */
#include "kk_auto.h"

int Kk_072B96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t d2, d3;
    uint16_t gain, d2w;
    (void)m;

    d2 = d0 >> 24;                                                 /* 0x072B96 bfextu d0{0:8},d2 */
    gain = (uint16_t)d2;
    d3 = (uint32_t)gain * (uint32_t)(d0 & 0xFFu);                  /* 0x072B9A..0x072B9E moveq #0,d3 ; move.b d0,d3 ; mulu.w d2,d3 */
    r->d[5] = set_word(r->d[5], (uint16_t)d3);                     /* 0x072BA0 move.w d3,d5 */

    d0 = set_word(d0, (uint16_t)((uint16_t)d0 >> 8));              /* 0x072BA2 lsr.w #$8,d0 */
    d3 = (uint32_t)gain * (uint32_t)(uint16_t)d0;                  /* 0x072BA4..0x072BA6 move.w d0,d3 ; mulu.w d2,d3 */
    r->d[4] = set_word(r->d[4], (uint16_t)d3);                     /* 0x072BA8 move.w d3,d4 */

    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x072BAA swap d0 */
    d3 = (uint32_t)gain * (uint32_t)(d0 & 0xFFu);                  /* 0x072BAC..0x072BB0 moveq #0,d3 ; move.b d0,d3 ; mulu.w d2,d3 */

    d2w = (uint16_t)(gain - 0x0100u);                              /* 0x072BB2 subi.w #$100,d2 */
    d2w = (uint16_t)(0u - d2w);                                    /* 0x072BB6 neg.w d2 */
    d2w = (uint16_t)(d2w << 3);                                    /* 0x072BB8 lsl.w #$3,d2 */

    r->d[0] = d0;
    r->d[2] = set_word(d2, d2w);
    r->d[3] = d3;
    r->a[7] += 4u;                                                 /* 0x072BBA rts */
    return 0;
}
