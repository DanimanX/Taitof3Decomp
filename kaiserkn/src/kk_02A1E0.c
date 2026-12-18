/* ROM 0x02A1E0: 1024-step cosine lookup in D0.w (quarter-wave sine table at 0x02A1F8..0x02A3F8), sign-extended to D0.l. */
#include "kk_auto.h"

int Kk_02A1E0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 0x03FFu);                  /* 0x02A1E0 andi.w #$3ff,d0 */
    uint16_t idx;
    uint32_t a0;
    int16_t val;

    if (d0w >= 0x0300u) {                                          /* 0x02A1E4..0x02A1E8 cmpi.w #$300,d0 ; bcc.b $2a198 */
        idx = (uint16_t)(d0w & 0x00FFu);                           /* 0x02A198 andi.w #$ff,d0 */
        a0 = 0x0002A1F8u;                                          /* 0x02A19C lea.l $2a1f8(pc),a0 */
        val = (int16_t)rd16(m, a0 + (uint32_t)((int32_t)(int16_t)idx * 2)); /* 0x02A1A0 move.w (a0,d0.w*2),d0 */
    } else if (d0w >= 0x0200u) {                                   /* 0x02A1EA..0x02A1EE cmpi.w #$200,d0 ; bcc.b $2a1cc */
        idx = (uint16_t)(-(int16_t)(d0w & 0x00FFu));               /* 0x02A1CC..0x02A1D4 andi.w #$ff,d0 ; neg.w d0 */
        a0 = 0x0002A3F8u;                                          /* 0x02A1D0 lea.l $2a3f8(pc),a0 */
        val = (int16_t)(-rd16(m, a0 + (uint32_t)((int32_t)(int16_t)idx * 2))); /* 0x02A1D6..0x02A1DA move.w (a0,d0.w*2),d0 ; neg.w d0 */
    } else if (d0w >= 0x0100u) {                                   /* 0x02A1F0..0x02A1F4 cmpi.w #$100,d0 ; bcc.b $2a1ba */
        idx = (uint16_t)(d0w & 0x00FFu);                           /* 0x02A1BA andi.w #$ff,d0 */
        a0 = 0x0002A1F8u;                                          /* 0x02A1BE lea.l $2a1f8(pc),a0 */
        val = (int16_t)(-rd16(m, a0 + (uint32_t)((int32_t)(int16_t)idx * 2))); /* 0x02A1C2..0x02A1C6 move.w (a0,d0.w*2),d0 ; neg.w d0 */
    } else {                                                       /* 0x02A1F6 bra.b $2a1a8 */
        idx = (uint16_t)(-(int16_t)(d0w & 0x00FFu));               /* 0x02A1A8..0x02A1B0 andi.w #$ff,d0 ; neg.w d0 */
        a0 = 0x0002A3F8u;                                          /* 0x02A1AC lea.l $2a3f8(pc),a0 */
        val = (int16_t)rd16(m, a0 + (uint32_t)((int32_t)(int16_t)idx * 2)); /* 0x02A1B2 move.w (a0,d0.w*2),d0 */
    }

    r->a[0] = a0;
    r->d[0] = (uint32_t)(int32_t)val;                              /* 0x02A1A4/B6/C8/DC ext.l d0 */
    r->a[7] += 4u;                                                 /* 0x02A1A6/B8/CA/DE rts */
    return 0;
}
