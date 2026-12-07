/* ROM 0x00ACAC: atan2/distance table lookup (quadrant -dx, -dy, scale 1/4;
 * adds 0x80 to angle byte, scales distance byte by << 2). */
#include "gl_auto.h"

int Gl_00ACAC(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = (uint16_t)((uint16_t)r->d[2] + 2u);                  /* 0x00ACAC addq.w #2, d2 */
    uint16_t d3 = (uint16_t)((uint16_t)r->d[3] + 2u);                  /* 0x00ACAE addq.w #2, d3 */
    uint32_t a0;
    uint8_t angle;

    d3 = (uint16_t)((d3 << 5) & 0xFF80u);                              /* 0x00ACB0..0x00ACB2 lsl.w #5, d3 ; andi.w #$ff80, d3 */
    d2 = (uint16_t)(((d2 >> 1) & 0xFFFEu) + d3);                       /* 0x00ACB6..0x00ACBC lsr.w #1, d2 ; andi.w #$fffe, d2 ; add.w d3, d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;

    a0 = r->a[0] + (uint32_t)(int32_t)(int16_t)d2;                     /* 0x00ACBE adda.w d2, a0 */
    angle = (uint8_t)(rd8(m, a0) + 0x80u);                             /* 0x00ACC0..0x00ACC2 move.b (a0)+, d0 ; addi.b #$80, d0 */
    a0 += 1u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | angle;
    r->a[0] = a0;

    r->d[1] = (uint32_t)(uint16_t)((uint16_t)rd8(m, a0) << 2);         /* 0x00ACC6..0x00ACCC moveq #0, d1 ; move.b (a0), d1 ; add.w d1, d1 (x2) */
    r->a[7] += 4u;                                                     /* 0x00ACCE rts */
    return 0;
}
