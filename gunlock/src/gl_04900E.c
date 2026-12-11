/* ROM 0x04900E: index the long-pair table at $49078 by (-(byte)D0 + $80 + D1)
 * and return D0 = -T[0], D1 = T[1], A0 = &T[1]. */
#include "gl_auto.h"

int Gl_04900E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t a0;

    /* 0x04900E neg.b d0 */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(0u - (d0 & 0xFFu));
    /* 0x049010 addi.b #$80, d0 */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((d0 & 0xFFu) + 0x80u);
    /* 0x049014 add.w d1, d0 */
    d0 = set_word(d0, (uint16_t)((d0 & 0xFFFFu) + (d1 & 0xFFFFu)));
    /* 0x049016 lea.l $60(pc,d0.w), a0 -> 0x049078 + sign_ext16(D0.w) */
    a0 = 0x00049078u + (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu);
    /* 0x04901C move.l (a0)+, d0 ; 0x049020 neg.l d0 */
    d0 = 0u - rd32(m, a0);
    a0 += 4u;
    /* 0x04901E move.l (a0), d1 */
    d1 = rd32(m, a0);

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x049022 rts */
    return 0;
}
