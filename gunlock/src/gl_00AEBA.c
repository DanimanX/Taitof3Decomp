/* ROM 0x00AEBA: atan2/distance table lookup (quadrant +dx, -dy, scale 1/2;
 * negates angle byte, scales distance byte by << 1). */
#include "gl_auto.h"

int Gl_00AEBA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = (uint16_t)((uint16_t)r->d[2] + 1u);                  /* 0x00AEBA addq.w #1, d2 */
    uint16_t d3 = (uint16_t)((uint16_t)r->d[3] + 1u);                  /* 0x00AEBC addq.w #1, d3 */
    uint32_t a0;
    uint8_t angle;

    d3 = (uint16_t)((d3 << 6) & 0xFF80u);                              /* 0x00AEBE..0x00AEC0 lsl.w #6, d3 ; andi.w #$ff80, d3 */
    d2 = (uint16_t)((d2 & 0xFFFEu) + d3);                              /* 0x00AEC4..0x00AEC8 andi.w #$fffe, d2 ; add.w d3, d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;

    a0 = r->a[0] + (uint32_t)(int32_t)(int16_t)d2;                     /* 0x00AECA adda.w d2, a0 */
    angle = (uint8_t)(0u - rd8(m, a0));                                /* 0x00AECC..0x00AECE move.b (a0)+, d0 ; neg.b d0 */
    a0 += 1u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | angle;
    r->a[0] = a0;

    r->d[1] = (uint32_t)(uint16_t)((uint16_t)rd8(m, a0) << 1);         /* 0x00AED0..0x00AED4 moveq #0, d1 ; move.b (a0), d1 ; add.w d1, d1 */
    r->a[7] += 4u;                                                     /* 0x00AED6 rts */
    return 0;
}
