/* ROM 0x02AC20: return -1 in D0 if |D2.w| >= D0.w, else enter 0x02ABB0 approach loop (yields via 0x000A86 VBlank task switch). */
#include "kk_auto.h"

int Kk_02AC20(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 0xFFFFu);
    uint16_t d2w = (uint16_t)(r->d[2] & 0xFFFFu);
    (void)m;

    if ((int16_t)d2w < 0) {                                        /* 0x02AC20..0x02AC22 tst.w d2 ; bpl.b $2ac26 */
        /* 0x02AC24 (no capture reaches it yet, not counted) */
        d2w = (uint16_t)(-(int16_t)d2w);
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
    }
    if (d2w >= d0w) {                                              /* 0x02AC26..0x02AC28 cmp.w d0,d2 ; bcc.w $2a516 */
        r->d[0] = 0xFFFFFFFFu;                                     /* 0x02A516 moveq #$ff,d0 */
        r->a[7] += 4u;                                             /* 0x02A518 rts */
        return 0;
    }
    /* 0x02AC2C bra.b $2abb0 -> 0x02A8A2 -> 0x000A86 (task yield / VBlank wait across frames) */
    return -1;
}
