/* ROM 0x032686: duplicate low byte of D4 into high byte of low word, set A2 table, and tail-call 0x032696 */
#include "gl_auto.h"

int Gl_032686(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(uint8_t)r->d[4];          /* 0x032686..0x032688 moveq #0,d0; move.b d4,d0 */
    uint16_t d4w = (uint16_t)(((r->d[4] & 0xFFu) << 8) | d0w); /* 0x03268A..0x03268C lsl.w #8,d4; move.b d0,d4 */

    r->d[4] = set_word(r->d[4], d4w);
    d0w = (uint16_t)(d0w << 6);                         /* 0x03268E lsl.w #6,d0 */
    r->d[0] = (uint32_t)d0w;
    r->a[2] = 0x00035050u + (uint32_t)(int32_t)(int16_t)d0w; /* 0x032690 lea.l $29be(pc,d0.w),a2 */
    return Gl_032696(m, r);                             /* falls through to 0x032696 */
}
