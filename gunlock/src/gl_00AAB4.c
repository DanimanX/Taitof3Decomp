/* ROM 0x00AAB4: atan2/distance table lookup (quadrant -dx, +dy, scale 1/8;
 * negates angle byte and adds 0x80, scales distance byte by << 4). */
#include "gl_auto.h"

int Gl_00AAB4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = (uint16_t)((uint16_t)r->d[2] + 8u);                  /* 0x00AAB4 addq.w #8, d2 */
    uint16_t d3 = (uint16_t)((uint16_t)r->d[3] + 8u);                  /* 0x00AAB6 addq.w #8, d3 */
    uint32_t a0;
    uint8_t angle;

    d3 = (uint16_t)((d3 << 3) & 0xFF80u);                              /* 0x00AAB8..0x00AABA lsl.w #3, d3 ; andi.w #$ff80, d3 */
    d2 = (uint16_t)(((d2 >> 3) & 0xFFFEu) + d3);                       /* 0x00AABE..0x00AAC4 lsr.w #3, d2 ; andi.w #$fffe, d2 ; add.w d3, d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;

    a0 = r->a[0] + (uint32_t)(int32_t)(int16_t)d2;                     /* 0x00AAC6 adda.w d2, a0 */
    angle = (uint8_t)((uint8_t)(0u - rd8(m, a0)) + 0x80u);             /* 0x00AAC8..0x00AACC move.b (a0)+, d0 ; neg.b d0 ; addi.b #$80, d0 */
    a0 += 1u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | angle;
    r->a[0] = a0;

    r->d[1] = (uint32_t)(uint16_t)((uint16_t)rd8(m, a0) << 4);         /* 0x00AAD0..0x00AAD4 moveq #0, d1 ; move.b (a0), d1 ; lsl.w #4, d1 */
    r->a[7] += 4u;                                                     /* 0x00AAD6 rts */
    return 0;
}
