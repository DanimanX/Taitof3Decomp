/* ROM 0x00AB00: atan2/distance table lookup (quadrant -dx, +dy, scale 1/32;
 * negates angle byte and adds 0x80, scales distance byte by << 6). */
#include "gl_auto.h"

int Gl_00AB00(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = (uint16_t)((uint16_t)r->d[2] + 0x20u);               /* 0x00AB00..0x00AB02 moveq #$20, d1 ; add.w d1, d2 */
    uint16_t d3 = (uint16_t)((uint16_t)r->d[3] + 0x20u);               /* 0x00AB04 add.w d1, d3 */
    uint32_t a0;
    uint8_t angle;

    d3 = (uint16_t)((d3 << 1) & 0xFF80u);                              /* 0x00AB06..0x00AB08 add.w d3, d3 ; andi.w #$ff80, d3 */
    d2 = (uint16_t)(((d2 >> 5) & 0xFFFEu) + d3);                       /* 0x00AB0C..0x00AB12 lsr.w #5, d2 ; andi.w #$fffe, d2 ; add.w d3, d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;

    a0 = r->a[0] + (uint32_t)(int32_t)(int16_t)d2;                     /* 0x00AB14 adda.w d2, a0 */
    angle = (uint8_t)((uint8_t)(0u - rd8(m, a0)) + 0x80u);             /* 0x00AB16..0x00AB1A move.b (a0)+, d0 ; neg.b d0 ; addi.b #$80, d0 */
    a0 += 1u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | angle;
    r->a[0] = a0;

    r->d[1] = (uint32_t)(uint16_t)((uint16_t)rd8(m, a0) << 6);         /* 0x00AB1E..0x00AB22 moveq #0, d1 ; move.b (a0), d1 ; lsl.w #6, d1 */
    r->a[7] += 4u;                                                     /* 0x00AB24 rts */
    return 0;
}
