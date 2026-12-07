/* ROM 0x00A88A: Q1 atan2/distance table lookup (scale tier 4: round +8, dy<<3, dx>>3, dist<<4). */
#include "gl_auto.h"

int Gl_00A88A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = (uint16_t)(r->d[2] & 0xFFFFu);
    uint16_t d3 = (uint16_t)(r->d[3] & 0xFFFFu);
    uint32_t a0 = r->a[0];
    uint8_t ang;
    uint16_t dist;

    d2 = (uint16_t)(d2 + 8u);                   /* 0x00A88A addq.w #$8, d2 */
    d3 = (uint16_t)(d3 + 8u);                   /* 0x00A88C addq.w #$8, d3 */
    d3 = (uint16_t)((d3 << 3) & 0xFF80u);       /* 0x00A88E..0x00A890 */
    d2 = (uint16_t)((d2 >> 3) & 0xFFFEu);       /* 0x00A894..0x00A896 */
    d2 = (uint16_t)(d2 + d3);                   /* 0x00A89A add.w d3, d2 */
    a0 += (uint32_t)(int32_t)(int16_t)d2;       /* 0x00A89C adda.w d2, a0 */

    ang = rd8(m, a0);                           /* 0x00A89E move.b (a0)+, d0 */
    a0 += 1u;
    dist = (uint16_t)((uint16_t)rd8(m, a0) << 4); /* 0x00A8A0..0x00A8A4 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | ang;
    r->d[1] = dist;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    r->a[0] = a0;
    r->a[7] += 4u;                              /* 0x00A8A6 rts */
    return 0;
}
