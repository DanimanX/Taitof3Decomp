/* ROM 0x070050: lookup angle (D0.b) and scaled magnitude (D1.l) in table A0 at coarse step 8. */
#include "kk_auto.h"

int Kk_070050(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d3w = (uint16_t)(((uint16_t)(r->d[3] + 8u) << 3) & 0xFF80u); /* 0x070050..0x070054 addq.w #8,d3 ; lsl.w #3,d3 ; andi.w #$ff80,d3 */
    uint16_t d2w = (uint16_t)(((uint16_t)r->d[2] >> 3) & 0xFFFEu); /* 0x070058..0x07005A lsr.w #3,d2 ; andi.w #$fffe,d2 */
    uint32_t a0;
    uint8_t d0b;
    uint16_t d1w;

    d2w = (uint16_t)(d2w + d3w);                                   /* 0x07005E add.w d3,d2 */
    a0 = r->a[0] + (uint32_t)(int32_t)(int16_t)d2w;                /* 0x070060 adda.w d2,a0 */

    d0b = (uint8_t)(rd8(m, a0) + 0x80u);                           /* 0x070062..0x070064 move.b (a0)+,d0 ; addi.b #$80,d0 */
    a0 += 1u;
    d1w = (uint16_t)((uint16_t)rd8(m, a0) << 4);                   /* 0x070068..0x07006C moveq #0,d1 ; move.b (a0),d1 ; lsl.w #4,d1 */

    r->a[0] = a0;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    r->d[1] = (uint32_t)d1w;
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->a[7] += 4u;                                                 /* 0x07006E rts */
    return 0;
}
