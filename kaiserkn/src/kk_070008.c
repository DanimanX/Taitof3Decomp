/* ROM 0x070008: lookup angle (D0.b) and scaled magnitude (D1.l) in table A0 at coarse step 2. */
#include "kk_auto.h"

int Kk_070008(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d3w = (uint16_t)(((uint16_t)r->d[3] << 5) & 0xFF80u); /* 0x070008..0x07000A lsl.w #5,d3 ; andi.w #$ff80,d3 */
    uint16_t d2w = (uint16_t)(((uint16_t)r->d[2] >> 1) & 0xFFFEu); /* 0x07000E..0x070010 lsr.w #1,d2 ; andi.w #$fffe,d2 */
    uint32_t a0;
    uint8_t d0b;
    uint16_t d1w;

    d2w = (uint16_t)(d2w + d3w);                                   /* 0x070014 add.w d3,d2 */
    a0 = r->a[0] + (uint32_t)(int32_t)(int16_t)d2w;                /* 0x070016 adda.w d2,a0 */

    d0b = (uint8_t)(rd8(m, a0) + 0x80u);                           /* 0x070018..0x07001A move.b (a0)+,d0 ; addi.b #$80,d0 */
    a0 += 1u;
    d1w = (uint16_t)((uint16_t)rd8(m, a0) << 2);                   /* 0x07001E..0x070024 moveq #0,d1 ; move.b (a0),d1 ; add.w d1,d1 x2 */

    r->a[0] = a0;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    r->d[1] = (uint32_t)d1w;
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->a[7] += 4u;                                                 /* 0x070026 rts */
    return 0;
}
