/* ROM 0x048FE6: index the long-pair table at $49078 by (-(byte)D0 + $40 + D1)
 * and return the two entries swapped: D1 = T[0], D0 = T[1], A0 = &T[1]. */
#include "gl_auto.h"

int Gl_048FE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t a0;

    /* 0x048FE6 neg.b d0 */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(0u - (d0 & 0xFFu));
    /* 0x048FE8 addi.b #$40, d0 */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((d0 & 0xFFu) + 0x40u);
    /* 0x048FEC add.w d1, d0 */
    d0 = set_word(d0, (uint16_t)((d0 & 0xFFFFu) + (d1 & 0xFFFFu)));
    /* 0x048FEE lea.l $88(pc,d0.w), a0 -> 0x049078 + sign_ext16(D0.w) */
    a0 = 0x00049078u + (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu);
    /* 0x048FF4 move.l (a0)+, d1 */
    d1 = rd32(m, a0);
    a0 += 4u;
    /* 0x048FF6 move.l (a0), d0 */
    d0 = rd32(m, a0);

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x048FF8 rts */
    return 0;
}
