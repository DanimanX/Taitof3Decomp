/* ROM 0x02A1A8: look up cos-like table value at 0x02A3F8 - (D0 & 0xFF) * 2 and sign-extend to D0.l. */
#include "kk_auto.h"

int Kk_02A1A8(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 0x00FFu);                  /* 0x02A1A8 andi.w #$ff, d0 */
    uint32_t a0 = 0x0002A3F8u;                                     /* 0x02A1AC lea.l $2a3f8(pc), a0 */
    int16_t idx = (int16_t)(-(int16_t)d0w);                        /* 0x02A1B0 neg.w d0 */
    int16_t val = (int16_t)rd16(m, a0 + (int32_t)idx * 2);         /* 0x02A1B2 move.w (a0, d0.w * 2), d0 ; DATA 0x02A3F8-0x02A3F9: last word (0x4000) of the sine table 0x02A1F8, read here for D0.b = 0; the code starts at 0x02A3FA */

    r->a[0] = a0;
    r->d[0] = (uint32_t)(int32_t)val;                              /* 0x02A1B6 ext.l d0 */
    r->a[7] += 4u;                                                 /* 0x02A1B8 rts */
    return 0;
}
