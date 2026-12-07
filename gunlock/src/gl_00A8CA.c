/* ROM 0x00A8CA: Q1 atan2/distance table lookup (scale tier 6: round +32, dy<<1, dx>>5, dist<<6). */
#include "gl_auto.h"

int Gl_00A8CA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = (uint16_t)(r->d[2] & 0xFFFFu);
    uint16_t d3 = (uint16_t)(r->d[3] & 0xFFFFu);
    uint32_t a0 = r->a[0];
    uint8_t ang;
    uint16_t dist;

    d2 = (uint16_t)(d2 + 0x20u);                /* 0x00A8CA..0x00A8CC moveq #$20,d1 ; add.w d1,d2 */
    d3 = (uint16_t)(d3 + 0x20u);                /* 0x00A8CE add.w d1,d3 */
    d3 = (uint16_t)((d3 << 1) & 0xFF80u);       /* 0x00A8D0..0x00A8D2 */
    d2 = (uint16_t)((d2 >> 5) & 0xFFFEu);       /* 0x00A8D6..0x00A8D8 */
    d2 = (uint16_t)(d2 + d3);                   /* 0x00A8DC add.w d3, d2 */
    a0 += (uint32_t)(int32_t)(int16_t)d2;       /* 0x00A8DE adda.w d2, a0 */

    ang = rd8(m, a0);                           /* 0x00A8E0 move.b (a0)+, d0 */
    a0 += 1u;
    dist = (uint16_t)((uint16_t)rd8(m, a0) << 6); /* 0x00A8E2..0x00A8E6 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | ang;
    r->d[1] = dist;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    r->a[0] = a0;
    r->a[7] += 4u;                              /* 0x00A8E8 rts */
    return 0;
}
