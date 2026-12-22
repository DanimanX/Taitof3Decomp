/* ROM 0x047D46: scale high byte of D0.w (D0.w & 0xFF00) by 0xAB or 0xAA depending on A5-0x7EFA into D1. */
#include "kk_auto.h"

int Kk_047D46(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)rd16(m, r->a[5] - 0x7EFAu) < 0) goto L_047D56;         /* 0x047D46 tst.w -$7efa(a5); 0x047D4A bmi $47d56 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                     /* 0x047D4C move.w d0,d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0u;                             /* 0x047D4E clr.b d1 */
    r->d[1] = (uint32_t)(uint16_t)r->d[1] * 0x00ABu;                    /* 0x047D50 mulu.w #$ab,d1 */
    r->a[7] += 4u; return 0;                                            /* 0x047D54 rts */
L_047D56:
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                     /* 0x047D56 move.w d0,d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0u;                             /* 0x047D58 clr.b d1 */
    r->d[1] = (uint32_t)(uint16_t)r->d[1] * 0x00AAu;                    /* 0x047D5A mulu.w #$aa,d1 */
    r->a[7] += 4u; return 0;                                            /* 0x047D5E rts */
}
