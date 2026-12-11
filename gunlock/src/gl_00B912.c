/* ROM 0x00B912: fold D2/D3 into a tile index (D2 rounded down to even,
 * D3 shifted into the 0x80-granular row) and return (byte at A0+1+index)*2. */
#include "gl_auto.h"

int Gl_00B912(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2w, d3w, d1w;

    /* 0x00B912 addq.w #1,d2 */
    d2w = (uint16_t)(r->d[2] + 1u);
    /* 0x00B914 addq.w #1,d3 */
    d3w = (uint16_t)(r->d[3] + 1u);
    /* 0x00B916 lsl.w #6,d3 */
    d3w = (uint16_t)(d3w << 6);
    /* 0x00B918 andi.w #$ff80,d3 */
    d3w &= 0xFF80u;
    /* 0x00B91C andi.w #$fffe,d2 */
    d2w &= 0xFFFEu;
    /* 0x00B920 add.w d3,d2 */
    d2w = (uint16_t)(d2w + d3w);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;

    /* 0x00B922 moveq #0,d1 */
    r->d[1] = 0u;
    /* 0x00B924 move.b $1(a0,d2.w),d1 */
    d1w = rd8(m, r->a[0] + 1u + (uint32_t)(int32_t)(int16_t)d2w);
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1w;
    /* 0x00B928 add.w d1,d1 */
    d1w = (uint16_t)(d1w * 2u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;

    /* 0x00B92A rts */
    r->a[7] += 4u;
    return 0;
}
