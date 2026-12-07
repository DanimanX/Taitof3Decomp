/* ROM 0x00B714: compute negated quadrant angle at tier 2 from (d2,d3) using LUT at a0 */
#include "gl_auto.h"

int Gl_00B714(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = (uint16_t)r->d[2];
    uint16_t d3 = (uint16_t)r->d[3];
    uint8_t d0;

    d2 = (uint16_t)(d2 + 2u);                           /* 0x00B714 addq.w #$2, d2 */
    d3 = (uint16_t)(d3 + 2u);                           /* 0x00B716 addq.w #$2, d3 */
    d3 = (uint16_t)((d3 << 5) & 0xFF80u);               /* 0x00B718..0x00B71A lsl.w #5, d3 ; andi.w #$ff80, d3 */
    d2 = (uint16_t)((d2 >> 1) & 0xFFFEu);               /* 0x00B71E..0x00B720 lsr.w #1, d2 ; andi.w #$fffe, d2 */
    d2 = (uint16_t)(d2 + d3);                           /* 0x00B724 add.w d3, d2 */
    d0 = rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d2); /* 0x00B726 move.b (a0, d2.w), d0 */
    d0 = (uint8_t)(-(int8_t)d0);                        /* 0x00B72A neg.b d0 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    r->d[2] = set_word(r->d[2], d2);
    r->d[3] = set_word(r->d[3], d3);
    r->a[7] += 4u;                                      /* 0x00B72C rts */
    return 0;
}
