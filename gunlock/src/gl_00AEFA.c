/* ROM 0x00AEFA: atan2/distance table lookup (quadrant +dx, -dy, scale 1/8;
 * negates angle byte, scales distance byte by << 3). */
#include "gl_auto.h"

int Gl_00AEFA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = (uint16_t)((uint16_t)r->d[2] + 4u);                  /* 0x00AEFA addq.w #4, d2 */
    uint16_t d3 = (uint16_t)((uint16_t)r->d[3] + 4u);                  /* 0x00AEFC addq.w #4, d3 */
    uint32_t a0;
    uint8_t angle;

    d3 = (uint16_t)((d3 << 4) & 0xFF80u);                              /* 0x00AEFE..0x00AF00 lsl.w #4, d3 ; andi.w #$ff80, d3 */
    d2 = (uint16_t)(((d2 >> 2) & 0xFFFEu) + d3);                       /* 0x00AF04..0x00AF0A lsr.w #2, d2 ; andi.w #$fffe, d2 ; add.w d3, d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;

    a0 = r->a[0] + (uint32_t)(int32_t)(int16_t)d2;                     /* 0x00AF0C adda.w d2, a0 */
    angle = (uint8_t)(0u - rd8(m, a0));                                /* 0x00AF0E..0x00AF10 move.b (a0)+, d0 ; neg.b d0 */
    a0 += 1u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | angle;
    r->a[0] = a0;

    r->d[1] = (uint32_t)(uint16_t)((uint16_t)rd8(m, a0) << 3);         /* 0x00AF12..0x00AF1A moveq #0, d1 ; move.b (a0), d1 ; add.w d1, d1 (x3) */
    r->a[7] += 4u;                                                     /* 0x00AF1C rts */
    return 0;
}
