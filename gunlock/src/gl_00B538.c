/* ROM 0x00B538: compute quadrant angle (+ 0x80) at tier 3 from (d2,d3) using LUT at a0 */
#include "gl_auto.h"

int Gl_00B538(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = (uint16_t)r->d[2];
    uint16_t d3 = (uint16_t)r->d[3];
    uint8_t d0;

    d2 = (uint16_t)(d2 + 4u);                           /* 0x00B538 addq.w #$4, d2 */
    d3 = (uint16_t)(d3 + 4u);                           /* 0x00B53A addq.w #$4, d3 */
    d3 = (uint16_t)((d3 << 4) & 0xFF80u);               /* 0x00B53C..0x00B53E lsl.w #4, d3 ; andi.w #$ff80, d3 */
    d2 = (uint16_t)((d2 >> 2) & 0xFFFEu);               /* 0x00B542..0x00B544 lsr.w #2, d2 ; andi.w #$fffe, d2 */
    d2 = (uint16_t)(d2 + d3);                           /* 0x00B548 add.w d3, d2 */
    d0 = rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d2); /* 0x00B54A move.b (a0, d2.w), d0 */
    d0 = (uint8_t)(d0 + 0x80u);                         /* 0x00B54E addi.b #$80, d0 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    r->d[2] = set_word(r->d[2], d2);
    r->d[3] = set_word(r->d[3], d3);
    r->a[7] += 4u;                                      /* 0x00B552 rts */
    return 0;
}
