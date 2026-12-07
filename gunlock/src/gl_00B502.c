/* ROM 0x00B502: compute quadrant angle (+ 0x80) at tier 1 from (d2,d3) using LUT at a0 */
#include "gl_auto.h"

int Gl_00B502(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = (uint16_t)r->d[2];
    uint16_t d3 = (uint16_t)r->d[3];
    uint8_t d0;

    d2 = (uint16_t)(d2 + 1u);                           /* 0x00B502 addq.w #$1, d2 */
    d3 = (uint16_t)(d3 + 1u);                           /* 0x00B504 addq.w #$1, d3 */
    d3 = (uint16_t)((d3 << 6) & 0xFF80u);               /* 0x00B506..0x00B508 lsl.w #6, d3 ; andi.w #$ff80, d3 */
    d2 = (uint16_t)(d2 & 0xFFFEu);                      /* 0x00B50C andi.w #$fffe, d2 */
    d2 = (uint16_t)(d2 + d3);                           /* 0x00B510 add.w d3, d2 */
    d0 = rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d2); /* 0x00B512 move.b (a0, d2.w), d0 */
    d0 = (uint8_t)(d0 + 0x80u);                         /* 0x00B516 addi.b #$80, d0 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    r->d[2] = set_word(r->d[2], d2);
    r->d[3] = set_word(r->d[3], d3);
    r->a[7] += 4u;                                      /* 0x00B51A rts */
    return 0;
}
