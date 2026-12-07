/* ROM 0x00AA8C: Q2 atan2/distance table lookup (scale tier 3: round +4, dy<<4, dx>>2, angle = 0x80 - tbl, dist<<3). */
#include "gl_auto.h"

int Gl_00AA8C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = (uint16_t)(r->d[2] & 0xFFFFu);
    uint16_t d3 = (uint16_t)(r->d[3] & 0xFFFFu);
    uint32_t a0 = r->a[0];
    uint8_t ang;
    uint16_t dist;

    d2 = (uint16_t)(d2 + 4u);                   /* 0x00AA8C addq.w #$4, d2 */
    d3 = (uint16_t)(d3 + 4u);                   /* 0x00AA8E addq.w #$4, d3 */
    d3 = (uint16_t)((d3 << 4) & 0xFF80u);       /* 0x00AA90..0x00AA92 */
    d2 = (uint16_t)((d2 >> 2) & 0xFFFEu);       /* 0x00AA96..0x00AA98 */
    d2 = (uint16_t)(d2 + d3);                   /* 0x00AA9C add.w d3, d2 */
    a0 += (uint32_t)(int32_t)(int16_t)d2;       /* 0x00AA9E adda.w d2, a0 */

    ang = (uint8_t)((uint8_t)(-(int8_t)rd8(m, a0)) + 0x80u); /* 0x00AAA0..0x00AAA4 */
    a0 += 1u;
    dist = (uint16_t)((uint16_t)rd8(m, a0) << 3); /* 0x00AAA8..0x00AAB0 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | ang;
    r->d[1] = dist;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    r->a[0] = a0;
    r->a[7] += 4u;                              /* 0x00AAB2 rts */
    return 0;
}
