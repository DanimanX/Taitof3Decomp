/* ROM 0x00AC8C: atan2/distance table lookup (quadrant -dx, -dy, scale 1/2;
 * adds 0x80 to angle byte, scales distance byte by << 1). */
#include "gl_auto.h"

int Gl_00AC8C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = (uint16_t)((uint16_t)r->d[2] + 1u);                  /* 0x00AC8C addq.w #1, d2 */
    uint16_t d3 = (uint16_t)((uint16_t)r->d[3] + 1u);                  /* 0x00AC8E addq.w #1, d3 */
    uint32_t a0;
    uint8_t angle;

    d3 = (uint16_t)((d3 << 6) & 0xFF80u);                              /* 0x00AC90..0x00AC92 lsl.w #6, d3 ; andi.w #$ff80, d3 */
    d2 = (uint16_t)((d2 & 0xFFFEu) + d3);                              /* 0x00AC96..0x00AC9A andi.w #$fffe, d2 ; add.w d3, d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;

    a0 = r->a[0] + (uint32_t)(int32_t)(int16_t)d2;                     /* 0x00AC9C adda.w d2, a0 */
    angle = (uint8_t)(rd8(m, a0) + 0x80u);                             /* 0x00AC9E..0x00ACA0 move.b (a0)+, d0 ; addi.b #$80, d0 */
    a0 += 1u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | angle;
    r->a[0] = a0;

    r->d[1] = (uint32_t)(uint16_t)((uint16_t)rd8(m, a0) << 1);         /* 0x00ACA4..0x00ACA8 moveq #0, d1 ; move.b (a0), d1 ; add.w d1, d1 */
    r->a[7] += 4u;                                                     /* 0x00ACAA rts */
    return 0;
}
