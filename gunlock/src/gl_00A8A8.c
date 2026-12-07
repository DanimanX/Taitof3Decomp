/* ROM 0x00A8A8: Q1 atan2/distance table lookup (scale tier 5: round +16, dy<<2, dx>>4, dist<<5). */
#include "gl_auto.h"

int Gl_00A8A8(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = (uint16_t)(r->d[2] & 0xFFFFu);
    uint16_t d3 = (uint16_t)(r->d[3] & 0xFFFFu);
    uint32_t a0 = r->a[0];
    uint8_t ang;
    uint16_t dist;

    d2 = (uint16_t)(d2 + 0x10u);                /* 0x00A8A8..0x00A8AA moveq #$10,d1 ; add.w d1,d2 */
    d3 = (uint16_t)(d3 + 0x10u);                /* 0x00A8AC add.w d1,d3 */
    d3 = (uint16_t)((d3 << 2) & 0xFF80u);       /* 0x00A8AE..0x00A8B2 */
    d2 = (uint16_t)((d2 >> 4) & 0xFFFEu);       /* 0x00A8B6..0x00A8B8 */
    d2 = (uint16_t)(d2 + d3);                   /* 0x00A8BC add.w d3, d2 */
    a0 += (uint32_t)(int32_t)(int16_t)d2;       /* 0x00A8BE adda.w d2, a0 */

    ang = rd8(m, a0);                           /* 0x00A8C0 move.b (a0)+, d0 */
    a0 += 1u;
    dist = (uint16_t)((uint16_t)rd8(m, a0) << 5); /* 0x00A8C2..0x00A8C6 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | ang;
    r->d[1] = dist;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    r->a[0] = a0;
    r->a[7] += 4u;                              /* 0x00A8C8 rts */
    return 0;
}
