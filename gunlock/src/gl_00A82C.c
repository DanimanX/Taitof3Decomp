/* ROM 0x00A82C: Q1 atan2/distance table lookup (scale tier 1: round +1, dy<<6, dx>>0, dist<<1). */
#include "gl_auto.h"

int Gl_00A82C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = (uint16_t)(r->d[2] & 0xFFFFu);
    uint16_t d3 = (uint16_t)(r->d[3] & 0xFFFFu);
    uint32_t a0 = r->a[0];
    uint8_t ang;
    uint16_t dist;

    d2 = (uint16_t)(d2 + 1u);                   /* 0x00A82C addq.w #$1, d2 */
    d3 = (uint16_t)(d3 + 1u);                   /* 0x00A82E addq.w #$1, d3 */
    d3 = (uint16_t)((d3 << 6) & 0xFF80u);       /* 0x00A830..0x00A832 */
    d2 = (uint16_t)(d2 & 0xFFFEu);              /* 0x00A836 */
    d2 = (uint16_t)(d2 + d3);                   /* 0x00A83A add.w d3, d2 */
    a0 += (uint32_t)(int32_t)(int16_t)d2;       /* 0x00A83C adda.w d2, a0 */

    ang = rd8(m, a0);                           /* 0x00A83E move.b (a0)+, d0 */
    a0 += 1u;
    dist = (uint16_t)((uint16_t)rd8(m, a0) << 1); /* 0x00A840..0x00A844 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | ang;
    r->d[1] = dist;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    r->a[0] = a0;
    r->a[7] += 4u;                              /* 0x00A846 rts */
    return 0;
}
