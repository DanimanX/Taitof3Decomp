/* ROM 0x00AAD8: atan2/distance table lookup (quadrant -dx, +dy, scale 1/16;
 * negates angle byte and adds 0x80, scales distance byte by << 5). */
#include "gl_auto.h"

int Gl_00AAD8(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = (uint16_t)((uint16_t)r->d[2] + 0x10u);               /* 0x00AAD8..0x00AADA moveq #$10, d1 ; add.w d1, d2 */
    uint16_t d3 = (uint16_t)((uint16_t)r->d[3] + 0x10u);               /* 0x00AADC add.w d1, d3 */
    uint32_t a0;
    uint8_t angle;

    d3 = (uint16_t)((d3 << 2) & 0xFF80u);                              /* 0x00AADE..0x00AAE2 add.w d3, d3 (x2) ; andi.w #$ff80, d3 */
    d2 = (uint16_t)(((d2 >> 4) & 0xFFFEu) + d3);                       /* 0x00AAE6..0x00AAEC lsr.w #4, d2 ; andi.w #$fffe, d2 ; add.w d3, d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;

    a0 = r->a[0] + (uint32_t)(int32_t)(int16_t)d2;                     /* 0x00AAEE adda.w d2, a0 */
    angle = (uint8_t)((uint8_t)(0u - rd8(m, a0)) + 0x80u);             /* 0x00AAF0..0x00AAF4 move.b (a0)+, d0 ; neg.b d0 ; addi.b #$80, d0 */
    a0 += 1u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | angle;
    r->a[0] = a0;

    r->d[1] = (uint32_t)(uint16_t)((uint16_t)rd8(m, a0) << 5);         /* 0x00AAF8..0x00AAFC moveq #0, d1 ; move.b (a0), d1 ; lsl.w #5, d1 */
    r->a[7] += 4u;                                                     /* 0x00AAFE rts */
    return 0;
}
