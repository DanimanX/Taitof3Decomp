/* ROM 0x00AA66: Q2 atan2/distance table lookup (scale tier 2: round +2, dy<<5, dx>>1, angle = 0x80 - tbl, dist<<2). */
#include "gl_auto.h"

int Gl_00AA66(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = (uint16_t)(r->d[2] & 0xFFFFu);
    uint16_t d3 = (uint16_t)(r->d[3] & 0xFFFFu);
    uint32_t a0 = r->a[0];
    uint8_t ang;
    uint16_t dist;

    d2 = (uint16_t)(d2 + 2u);                   /* 0x00AA66 addq.w #$2, d2 */
    d3 = (uint16_t)(d3 + 2u);                   /* 0x00AA68 addq.w #$2, d3 */
    d3 = (uint16_t)((d3 << 5) & 0xFF80u);       /* 0x00AA6A..0x00AA6C */
    d2 = (uint16_t)((d2 >> 1) & 0xFFFEu);       /* 0x00AA70..0x00AA72 */
    d2 = (uint16_t)(d2 + d3);                   /* 0x00AA76 add.w d3, d2 */
    a0 += (uint32_t)(int32_t)(int16_t)d2;       /* 0x00AA78 adda.w d2, a0 */

    ang = (uint8_t)((uint8_t)(-(int8_t)rd8(m, a0)) + 0x80u); /* 0x00AA7A..0x00AA7E */
    a0 += 1u;
    dist = (uint16_t)((uint16_t)rd8(m, a0) << 2); /* 0x00AA82..0x00AA88 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | ang;
    r->d[1] = dist;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    r->a[0] = a0;
    r->a[7] += 4u;                              /* 0x00AA8A rts */
    return 0;
}
