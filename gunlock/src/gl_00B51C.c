/* ROM 0x00B51C: compute quadrant angle (+ 0x80) at tier 2 from (d2,d3) using LUT at a0 */
#include "gl_auto.h"

int Gl_00B51C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = (uint16_t)r->d[2];
    uint16_t d3 = (uint16_t)r->d[3];
    uint8_t d0;

    d2 = (uint16_t)(d2 + 2u);                           /* 0x00B51C addq.w #$2, d2 */
    d3 = (uint16_t)(d3 + 2u);                           /* 0x00B51E addq.w #$2, d3 */
    d3 = (uint16_t)((d3 << 5) & 0xFF80u);               /* 0x00B520..0x00B522 lsl.w #5, d3 ; andi.w #$ff80, d3 */
    d2 = (uint16_t)((d2 >> 1) & 0xFFFEu);               /* 0x00B526..0x00B528 lsr.w #1, d2 ; andi.w #$fffe, d2 */
    d2 = (uint16_t)(d2 + d3);                           /* 0x00B52C add.w d3, d2 */
    d0 = rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d2); /* 0x00B52E move.b (a0, d2.w), d0 */
    d0 = (uint8_t)(d0 + 0x80u);                         /* 0x00B532 addi.b #$80, d0 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    r->d[2] = set_word(r->d[2], d2);
    r->d[3] = set_word(r->d[3], d3);
    r->a[7] += 4u;                                      /* 0x00B536 rts */
    return 0;
}
