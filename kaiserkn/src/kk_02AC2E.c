/* ROM 0x02AC2E: return -1 in D0 if |D2.w| <= D0.w, else enter 0x02ABB0 approach loop (yields via 0x000A86 VBlank task switch). */
#include "kk_auto.h"

int Kk_02AC2E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d2w = (uint16_t)r->d[2];

    if ((int16_t)d2w < 0) {                                        /* 0x02AC2E..0x02AC30 tst.w d2 ; bpl.b $2ac34 */
        /* 0x02AC32 (no capture reaches it yet, not counted) */
        d2w = (uint16_t)(-(int16_t)d2w);
        r->d[2] = set_word(r->d[2], d2w);
    }
    if (d2w <= d0w) {                                              /* 0x02AC34..0x02AC36 cmp.w d0,d2 ; bls.w $2a516 */
        return Kk_02A516(m, r);
    }
    /* 0x02AC3A bra.w $2abb0 -> 0x02A8A2 -> 0x000A86 (task yield / VBlank wait across frames) */
    return -1;
}
