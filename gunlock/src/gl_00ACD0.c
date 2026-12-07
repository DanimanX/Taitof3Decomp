/* ROM 0x00ACD0: atan2/distance table lookup (quadrant -dx, -dy, scale 1/8;
 * adds 0x80 to angle byte, scales distance byte by << 3). */
#include "gl_auto.h"

int Gl_00ACD0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = (uint16_t)((uint16_t)r->d[2] + 4u);                  /* 0x00ACD0 addq.w #4, d2 */
    uint16_t d3 = (uint16_t)((uint16_t)r->d[3] + 4u);                  /* 0x00ACD2 addq.w #4, d3 */
    uint32_t a0;
    uint8_t angle;

    d3 = (uint16_t)((d3 << 4) & 0xFF80u);                              /* 0x00ACD4..0x00ACD6 lsl.w #4, d3 ; andi.w #$ff80, d3 */
    d2 = (uint16_t)(((d2 >> 2) & 0xFFFEu) + d3);                       /* 0x00ACDA..0x00ACE0 lsr.w #2, d2 ; andi.w #$fffe, d2 ; add.w d3, d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;

    a0 = r->a[0] + (uint32_t)(int32_t)(int16_t)d2;                     /* 0x00ACE2 adda.w d2, a0 */
    angle = (uint8_t)(rd8(m, a0) + 0x80u);                             /* 0x00ACE4..0x00ACE6 move.b (a0)+, d0 ; addi.b #$80, d0 */
    a0 += 1u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | angle;
    r->a[0] = a0;

    r->d[1] = (uint32_t)(uint16_t)((uint16_t)rd8(m, a0) << 3);         /* 0x00ACEA..0x00ACF2 moveq #0, d1 ; move.b (a0), d1 ; add.w d1, d1 (x3) */
    r->a[7] += 4u;                                                     /* 0x00ACF4 rts */
    return 0;
}
