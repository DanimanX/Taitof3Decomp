/* ROM 0x054FDA: look up table pointer in ROM 0x054FF4 by A0+0x56 and sign of (int16_t)A0+0x60 into A0. */
#include "kk_auto.h"

int Kk_054FDA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0w = (uint16_t)(rd16(m, a0 + 0x56u) << 3);          /* 0x054FDA..0x054FE2 move.w $56(a0),d0 ; add.w d0,d0 x3 */

    if ((int16_t)rd16(m, a0 + 0x60u) >= 0) {                       /* 0x054FE4..0x054FEC tst.w $60(a0) ; bmi.w $54fee ; addq.w #4,d0 */
        d0w = (uint16_t)(d0w + 4u);
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = rd32(m, (uint32_t)(0x00054FF4 + (int32_t)(int16_t)d0w)); /* 0x054FEE movea.l $54ff4(pc,d0.w),a0 */
    r->a[7] += 4u;                                                 /* 0x054FF2 rts */
    return 0;
}
