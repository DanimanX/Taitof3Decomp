/* ROM 0x00B92C: compute tier-2 distance (d1.w = LUT[idx+1] << 2) from (d2,d3) using LUT at a0 */
#include "gl_auto.h"

int Gl_00B92C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = (uint16_t)r->d[2];
    uint16_t d3 = (uint16_t)r->d[3];
    uint16_t d1;

    d2 = (uint16_t)(d2 + 2u);                           /* 0x00B92C addq.w #$2, d2 */
    d3 = (uint16_t)(d3 + 2u);                           /* 0x00B92E addq.w #$2, d3 */
    d3 = (uint16_t)((d3 << 5) & 0xFF80u);               /* 0x00B930..0x00B932 lsl.w #5, d3 ; andi.w #$ff80, d3 */
    d2 = (uint16_t)((d2 >> 1) & 0xFFFEu);               /* 0x00B936..0x00B938 lsr.w #1, d2 ; andi.w #$fffe, d2 */
    d2 = (uint16_t)(d2 + d3);                           /* 0x00B93C add.w d3, d2 */
    d1 = rd8(m, r->a[0] + 1u + (uint32_t)(int32_t)(int16_t)d2); /* 0x00B93E..0x00B940 moveq #0,d1 ; move.b 1(a0,d2.w),d1 */
    d1 = (uint16_t)(d1 << 2);                           /* 0x00B944..0x00B946 add.w d1,d1 ; add.w d1,d1 */

    r->d[1] = (uint32_t)d1;
    r->d[2] = set_word(r->d[2], d2);
    r->d[3] = set_word(r->d[3], d3);
    r->a[7] += 4u;                                      /* 0x00B948 rts */
    return 0;
}
