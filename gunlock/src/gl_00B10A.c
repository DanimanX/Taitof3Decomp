/* ROM 0x00B10A: quadrant +dx/+dy tier-1 atan2 table lookup at (A0, D2.w) from (D2, D3). */
#include "gl_auto.h"

int Gl_00B10A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = (uint16_t)((uint16_t)r->d[2] + 1u);   /* 0x00B10A addq.w #$1, d2 */
    uint16_t d3 = (uint16_t)((uint16_t)r->d[3] + 1u);   /* 0x00B10C addq.w #$1, d3 */
    uint8_t angle;

    d3 = (uint16_t)((d3 << 6) & 0xFF80u);               /* 0x00B10E..0x00B110 lsl.w #6, d3 ; andi.w #$ff80, d3 */
    d2 = (uint16_t)((d2 & 0xFFFEu) + d3);               /* 0x00B114..0x00B118 andi.w #$fffe, d2 ; add.w d3, d2 */
    r->d[2] = set_word(r->d[2], d2);
    r->d[3] = set_word(r->d[3], d3);

    angle = rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d2); /* 0x00B11A move.b (a0, d2.w), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | angle;
    r->a[7] += 4u;                                      /* 0x00B11E rts */
    return 0;
}
