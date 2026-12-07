/* ROM 0x02EA64: scale signed 16-bit D0 and D1 by (256 - (D4 & 0xFF)) / 256 */
#include "gl_auto.h"

int Gl_02EA64(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d4w;
    int32_t p0, p1;

    push_long(m, r, r->d[4]);                           /* 0x02EA64 move.l d4, -(a7) */
    d4w = (uint16_t)r->d[4] & 0x00FFu;                  /* 0x02EA66 andi.w #$ff, d4 */
    d4w = (uint16_t)(-(int16_t)d4w + 0x0100);           /* 0x02EA6A..0x02EA6C neg.w d4 ; addi.w #$100, d4 */

    p0 = (int32_t)(int16_t)(uint16_t)r->d[0] * (int32_t)(int16_t)d4w; /* 0x02EA70 muls.w d4, d0 */
    r->d[0] = (uint32_t)(p0 >> 8);                      /* 0x02EA72 asr.l #8, d0 */

    p1 = (int32_t)(int16_t)(uint16_t)r->d[1] * (int32_t)(int16_t)d4w; /* 0x02EA74 muls.w d4, d1 */
    r->d[1] = (uint32_t)(p1 >> 8);                      /* 0x02EA76 asr.l #8, d1 */

    r->d[4] = rd32(m, r->a[7]);                         /* 0x02EA78 move.l (a7)+, d4 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x02EA7A rts */
    return 0;
}
