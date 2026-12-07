/* ROM 0x00B120: angle-only table lookup (quadrant +dx, +dy, scale 1/4;
 * reads angle byte from (A0, D2.w) without updating A0 or D1). */
#include "gl_auto.h"

int Gl_00B120(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = (uint16_t)((uint16_t)r->d[2] + 2u);                  /* 0x00B120 addq.w #2, d2 */
    uint16_t d3 = (uint16_t)((uint16_t)r->d[3] + 2u);                  /* 0x00B122 addq.w #2, d3 */
    uint8_t angle;

    d3 = (uint16_t)((d3 << 5) & 0xFF80u);                              /* 0x00B124..0x00B126 lsl.w #5, d3 ; andi.w #$ff80, d3 */
    d2 = (uint16_t)(((d2 >> 1) & 0xFFFEu) + d3);                       /* 0x00B12A..0x00B130 lsr.w #1, d2 ; andi.w #$fffe, d2 ; add.w d3, d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;

    angle = rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d2);          /* 0x00B132 move.b (a0, d2.w), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | angle;
    r->a[7] += 4u;                                                     /* 0x00B136 rts */
    return 0;
}
