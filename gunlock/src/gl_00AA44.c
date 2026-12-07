/* ROM 0x00AA44: Q2 atan2/distance table lookup (scale tier 1: round +1, dy<<6, dx>>0, angle = 0x80 - tbl, dist<<1). */
#include "gl_auto.h"

int Gl_00AA44(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = (uint16_t)(r->d[2] & 0xFFFFu);
    uint16_t d3 = (uint16_t)(r->d[3] & 0xFFFFu);
    uint32_t a0 = r->a[0];
    uint8_t ang;
    uint16_t dist;

    d2 = (uint16_t)(d2 + 1u);                   /* 0x00AA44 addq.w #$1, d2 */
    d3 = (uint16_t)(d3 + 1u);                   /* 0x00AA46 addq.w #$1, d3 */
    d3 = (uint16_t)((d3 << 6) & 0xFF80u);       /* 0x00AA48..0x00AA4A */
    d2 = (uint16_t)(d2 & 0xFFFEu);              /* 0x00AA4E */
    d2 = (uint16_t)(d2 + d3);                   /* 0x00AA52 add.w d3, d2 */
    a0 += (uint32_t)(int32_t)(int16_t)d2;       /* 0x00AA54 adda.w d2, a0 */

    ang = (uint8_t)((uint8_t)(-(int8_t)rd8(m, a0)) + 0x80u); /* 0x00AA56..0x00AA5A */
    a0 += 1u;
    dist = (uint16_t)((uint16_t)rd8(m, a0) << 1); /* 0x00AA5E..0x00AA62 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | ang;
    r->d[1] = dist;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    r->a[0] = a0;
    r->a[7] += 4u;                              /* 0x00AA64 rts */
    return 0;
}
