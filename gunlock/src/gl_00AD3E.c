/* ROM 0x00AD3E: atan2/distance table lookup (quadrant -dx, -dy, scale 1/32;
 * adds 0x80 to angle byte, scales distance byte by << 6). */
#include "gl_auto.h"

int Gl_00AD3E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = (uint16_t)((uint16_t)r->d[2] + 0x20u);               /* 0x00AD3E..0x00AD40 moveq #$20, d1 ; add.w d1, d2 */
    uint16_t d3 = (uint16_t)((uint16_t)r->d[3] + 0x20u);               /* 0x00AD42 add.w d1, d3 */
    uint32_t a0;
    uint8_t angle;

    d3 = (uint16_t)((d3 << 1) & 0xFF80u);                              /* 0x00AD44..0x00AD46 add.w d3, d3 ; andi.w #$ff80, d3 */
    d2 = (uint16_t)(((d2 >> 5) & 0xFFFEu) + d3);                       /* 0x00AD4A..0x00AD50 lsr.w #5, d2 ; andi.w #$fffe, d2 ; add.w d3, d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;

    a0 = r->a[0] + (uint32_t)(int32_t)(int16_t)d2;                     /* 0x00AD52 adda.w d2, a0 */
    angle = (uint8_t)(rd8(m, a0) + 0x80u);                             /* 0x00AD54..0x00AD56 move.b (a0)+, d0 ; addi.b #$80, d0 */
    a0 += 1u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | angle;
    r->a[0] = a0;

    r->d[1] = (uint32_t)(uint16_t)((uint16_t)rd8(m, a0) << 6);         /* 0x00AD5A..0x00AD5E moveq #0, d1 ; move.b (a0), d1 ; lsl.w #6, d1 */
    r->a[7] += 4u;                                                     /* 0x00AD60 rts */
    return 0;
}
