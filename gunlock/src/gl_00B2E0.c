/* ROM 0x00B2E0: look up Q2 (-dx, +dy) tier-0 atan2 angle byte at (A0, D2.w*2) and transform as 0x80 - byte. */
#include "gl_auto.h"

int Gl_00B2E0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = (uint16_t)((uint16_t)r->d[2] << 1);   /* 0x00B2E0 add.w d2, d2 */
    uint8_t d0 = rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d2); /* 0x00B2E2 move.b (a0, d2.w), d0 */

    d0 = (uint8_t)(0u - d0);                            /* 0x00B2E6 neg.b d0 */
    d0 = (uint8_t)(d0 + 0x80u);                         /* 0x00B2E8 addi.b #$80, d0 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    r->d[2] = set_word(r->d[2], d2);
    r->a[7] += 4u;                                      /* 0x00B2EC rts */
    return 0;
}
