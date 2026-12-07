/* ROM 0x00A868: Q1 atan2/distance table lookup (scale tier 3: round +4, dy<<4, dx>>2, dist<<3). */
#include "gl_auto.h"

int Gl_00A868(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = (uint16_t)(r->d[2] & 0xFFFFu);
    uint16_t d3 = (uint16_t)(r->d[3] & 0xFFFFu);
    uint32_t a0 = r->a[0];
    uint8_t ang;
    uint16_t dist;

    d2 = (uint16_t)(d2 + 4u);                   /* 0x00A868 addq.w #$4, d2 */
    d3 = (uint16_t)(d3 + 4u);                   /* 0x00A86A addq.w #$4, d3 */
    d3 = (uint16_t)((d3 << 4) & 0xFF80u);       /* 0x00A86C..0x00A86E */
    d2 = (uint16_t)((d2 >> 2) & 0xFFFEu);       /* 0x00A872..0x00A874 */
    d2 = (uint16_t)(d2 + d3);                   /* 0x00A878 add.w d3, d2 */
    a0 += (uint32_t)(int32_t)(int16_t)d2;       /* 0x00A87A adda.w d2, a0 */

    ang = rd8(m, a0);                           /* 0x00A87C move.b (a0)+, d0 */
    a0 += 1u;
    dist = (uint16_t)((uint16_t)rd8(m, a0) << 3); /* 0x00A87E..0x00A886 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | ang;
    r->d[1] = dist;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    r->a[0] = a0;
    r->a[7] += 4u;                              /* 0x00A888 rts */
    return 0;
}
