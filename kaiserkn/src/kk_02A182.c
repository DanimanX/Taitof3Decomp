/* ROM 0x02A182: 1024-step sine lookup in D0.w (quarter-wave sine table at 0x02A1F8..0x02A3F8), sign-extended to D0.l. */
#include "kk_auto.h"

int Kk_02A182(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 0x03FFu);                  /* 0x02A182 andi.w #$3ff,d0 */
    uint16_t idx;
    uint32_t a0;
    int16_t val;

    if (d0w >= 0x0300u) {                                          /* 0x02A186..0x02A18A cmpi.w #$300,d0 ; bcc.b $2a1cc */
        idx = (uint16_t)(-(int16_t)(d0w & 0x00FFu));               /* 0x02A1CC..0x02A1D4 andi.w #$ff,d0 ; neg.w d0 */
        a0 = 0x0002A3F8u;                                          /* 0x02A1D0 lea.l $2a3f8(pc),a0 */
        val = (int16_t)(-rd16(m, a0 + (uint32_t)((int32_t)(int16_t)idx * 2))); /* 0x02A1D6..0x02A1DA move.w (a0,d0.w*2),d0 ; neg.w d0 */
    } else if (d0w >= 0x0200u) {                                   /* 0x02A18C..0x02A190 cmpi.w #$200,d0 ; bcc.b $2a1ba */
        idx = (uint16_t)(d0w & 0x00FFu);                           /* 0x02A1BA andi.w #$ff,d0 */
        a0 = 0x0002A1F8u;                                          /* 0x02A1BE lea.l $2a1f8(pc),a0 */
        val = (int16_t)(-rd16(m, a0 + (uint32_t)((int32_t)(int16_t)idx * 2))); /* 0x02A1C2..0x02A1C6 move.w (a0,d0.w*2),d0 ; neg.w d0 */
    } else if (d0w >= 0x0100u) {                                   /* 0x02A192..0x02A196 cmpi.w #$100,d0 ; bcc.b $2a1a8 */
        idx = (uint16_t)(-(int16_t)(d0w & 0x00FFu));               /* 0x02A1A8..0x02A1B0 andi.w #$ff,d0 ; neg.w d0 */
        a0 = 0x0002A3F8u;                                          /* 0x02A1AC lea.l $2a3f8(pc),a0 */
        val = (int16_t)rd16(m, a0 + (uint32_t)((int32_t)(int16_t)idx * 2)); /* 0x02A1B2 move.w (a0,d0.w*2),d0 */
    } else {
        idx = (uint16_t)(d0w & 0x00FFu);                           /* 0x02A198 andi.w #$ff,d0 */
        a0 = 0x0002A1F8u;                                          /* 0x02A19C lea.l $2a1f8(pc),a0 */
        val = (int16_t)rd16(m, a0 + (uint32_t)((int32_t)(int16_t)idx * 2)); /* 0x02A1A0 move.w (a0,d0.w*2),d0 */
    }

    r->a[0] = a0;
    r->d[0] = (uint32_t)(int32_t)val;                              /* 0x02A1A4 / 0x02A1B6 / 0x02A1C8 / 0x02A1DC ext.l d0 */
    r->a[7] += 4u;                                                 /* 0x02A1A6 / 0x02A1B8 / 0x02A1CA / 0x02A1DE rts */
    return 0;
}
