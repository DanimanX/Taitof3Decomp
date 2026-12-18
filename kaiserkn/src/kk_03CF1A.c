/* ROM 0x03CF1A: add word (A0+0x18) to long score (A1+0xE0) clamped to 99,999,999 (0x05F5E0FF) unless (A1+2) is negative. */
#include "kk_auto.h"

int Kk_03CF1A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t d0 = (uint32_t)rd16(m, a0 + 0x18u);                    /* 0x03CF1A..0x03CF1C moveq #0,d0 ; move.w $18(a0),d0 */
    uint32_t sum;

    r->d[0] = d0;
    if ((int8_t)rd8(m, a1 + 2u) >= 0) {                            /* 0x03CF20..0x03CF24 tst.b $2(a1) ; bmi.b $3cf3c */
        sum = rd32(m, a1 + 0xE0u) + d0;                            /* 0x03CF26 add.l d0,$e0(a1) */
        wr32(m, a1 + 0xE0u, sum);
        if (sum > 0x05F5E0FFu) {                                   /* 0x03CF2A..0x03CF32 cmpi.l #$5f5e0ff,$e0(a1) ; bls.b $3cf3c */
            /* 0x03CF34 (no capture reaches it yet, not counted) */
            wr32(m, a1 + 0xE0u, 0x05F5E0FFu);
        }
    }
    r->a[7] += 4u;                                                 /* 0x03CF3C rts */
    return 0;
}
