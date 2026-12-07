/* ROM 0x00A848: Q1 atan2/distance table lookup (scale tier 2: round +2, dy<<5, dx>>1, dist<<2). */
#include "gl_auto.h"

int Gl_00A848(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = (uint16_t)(r->d[2] & 0xFFFFu);
    uint16_t d3 = (uint16_t)(r->d[3] & 0xFFFFu);
    uint32_t a0 = r->a[0];
    uint8_t ang;
    uint16_t dist;

    d2 = (uint16_t)(d2 + 2u);                   /* 0x00A848 addq.w #$2, d2 */
    d3 = (uint16_t)(d3 + 2u);                   /* 0x00A84A addq.w #$2, d3 */
    d3 = (uint16_t)((d3 << 5) & 0xFF80u);       /* 0x00A84C..0x00A84E */
    d2 = (uint16_t)((d2 >> 1) & 0xFFFEu);       /* 0x00A852..0x00A854 */
    d2 = (uint16_t)(d2 + d3);                   /* 0x00A858 add.w d3, d2 */
    a0 += (uint32_t)(int32_t)(int16_t)d2;       /* 0x00A85A adda.w d2, a0 */

    ang = rd8(m, a0);                           /* 0x00A85C move.b (a0)+, d0 */
    a0 += 1u;
    dist = (uint16_t)((uint16_t)rd8(m, a0) << 2); /* 0x00A85E..0x00A864 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | ang;
    r->d[1] = dist;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    r->a[0] = a0;
    r->a[7] += 4u;                              /* 0x00A866 rts */
    return 0;
}
