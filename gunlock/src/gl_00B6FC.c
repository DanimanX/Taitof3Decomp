/* ROM 0x00B6FC: index a byte table at (A0 + (int16)(D2+1 & ~1)) built from D2/D3
 * and negate that byte in the low byte of D0. */
#include "gl_auto.h"

int Gl_00B6FC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d2w, d3w;
    int32_t idx;
    uint8_t b;

    /* 0x00B6FC addq.w #$1,d2 */
    d2w = (uint16_t)((uint16_t)r->d[2] + 1u);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;

    /* 0x00B6FE addq.w #$1,d3 */
    d3w = (uint16_t)((uint16_t)r->d[3] + 1u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;

    /* 0x00B700 lsl.w #$6,d3 */
    d3w = (uint16_t)(d3w << 6);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;

    /* 0x00B702 andi.w #$ff80,d3 */
    d3w = (uint16_t)(d3w & 0xFF80u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;

    /* 0x00B706 andi.w #$fffe,d2 */
    d2w = (uint16_t)(d2w & 0xFFFEu);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;

    /* 0x00B70A add.w d3,d2 */
    d2w = (uint16_t)(d2w + d3w);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;

    /* 0x00B70C move.b (a0,d2.w),d0 : d2.w is a SIGNED word index */
    idx = (int32_t)(int16_t)d2w;
    b = rd8(m, a0 + (uint32_t)idx);

    /* 0x00B710 neg.b d0 : only the low byte changes */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)(uint8_t)(-(int8_t)b);

    /* 0x00B712 rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
