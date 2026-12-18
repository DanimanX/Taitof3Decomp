/* ROM 0x02C2B0: AI branch on A3+0x1A: if non-zero and D2.w < 0x80 with (A2+1 & 3) != 0 exit to 0x02C068, else yield via 0x02AAB8/0x02A902 -> 0x000A86. */
#include "kk_auto.h"

int Kk_02C2B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];

    if (rd16(m, a3 + 0x1Au) != 0u) {                               /* 0x02C2B0..0x02C2B4 tst.w $1a(a3) ; bne.w $2c346 */
        uint8_t d0b;
        if ((uint16_t)r->d[2] >= 0x0080u) {                        /* 0x02C346..0x02C34A cmpi.w #$80, d2 ; bcc.w $2c22e */
            /* 0x02C22E (no capture reaches it yet, not counted) -> 0x02A770 / 0x02AB1E -> 0x000A86 */
            return -1;
        }
        d0b = (uint8_t)(rd8(m, a2 + 1u) & 0x03u);                  /* 0x02C34E..0x02C352 move.b $1(a2), d0 ; andi.b #$3, d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        if (d0b != 0u) {                                           /* 0x02C356 bne.w $2c068 */
            return 0;                                              /* exits to 0x02C068 (stack untouched) */
        }
        /* 0x02C35A (no capture reaches it yet, not counted) -> 0x02AAB8 -> 0x02A8A2 -> 0x000A86 */
        return -1;
    }

    /* 0x02C2B8..0x02C2FA (no capture reaches it yet, not counted) -> 0x001FFA -> Kk_02AC2E -> 0x02A902 / 0x02AA3C -> 0x000A86 */
    return -1;
}
