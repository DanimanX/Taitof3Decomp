/* ROM 0x070600: sample byte from lookup table at (A0, D2.w) with +2 offset and scale 1, adding 0x80. */
#include "kk_auto.h"

int Kk_070600(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2w = (uint16_t)(r->d[2] + 2u);                       /* 0x070600 addq.w #2,d2 */
    uint16_t d3w = (uint16_t)(r->d[3] + 2u);                       /* 0x070602 addq.w #2,d3 */
    uint8_t d0b;

    d3w = (uint16_t)((d3w << 5) & 0xFF80u);                        /* 0x070604..0x070606 lsl.w #5,d3 ; andi.w #$ff80,d3 */
    d2w = (uint16_t)((d2w >> 1) & 0xFFFEu);                        /* 0x07060A..0x07060C lsr.w #1,d2 ; andi.w #$fffe,d2 */
    d2w = (uint16_t)(d2w + d3w);                                   /* 0x070610 add.w d3,d2 */

    d0b = rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d2w);       /* 0x070612 move.b (a0,d2.w),d0 */
    d0b = (uint8_t)(d0b + 0x80u);                                  /* 0x070616 addi.b #$80,d0 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->a[7] += 4u;                                                 /* 0x07061A rts */
    return 0;
}
