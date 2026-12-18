/* ROM 0x047D46: scale high byte of D0.w (D0.w & 0xFF00) by 0xAB or 0xAA depending on A5-0x7EFA into D1. */
#include "kk_auto.h"

int Kk_047D46(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w = (uint16_t)(r->d[0] & 0xFF00u);                  /* 0x047D4C/56 move.w d0,d1 ; clr.b d1 */
    uint16_t factor;

    if ((int16_t)rd16(m, r->a[5] - 0x7EFAu) < 0) {                 /* 0x047D46..0x047D4A tst.w -$7efa(a5) ; bmi.b $47d56 */
        factor = 0x00AAu;                                          /* 0x047D5A mulu.w #$aa,d1 */
    } else {
        factor = 0x00ABu;                                          /* 0x047D50 mulu.w #$ab,d1 */
    }
    r->d[1] = (uint32_t)d1w * (uint32_t)factor;
    r->a[7] += 4u;                                                 /* 0x047D54 / 0x047D5E rts */
    return 0;
}
