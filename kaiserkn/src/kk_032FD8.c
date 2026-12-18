/* ROM 0x032FD8: when D2.w > 0xC0 and projectile flag A2[+0x2C][+1] is negative, exit to 0x030FBC if A2+0x138 == 0 or D6 bit 29 is clear. */
#include "kk_auto.h"

int Kk_032FD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a1;

    if ((uint16_t)r->d[2] > 0x00C0u) {                             /* 0x032FD8..0x032FDC cmpi.w #$c0,d2 ; bhi.w $33044 */
        a1 = rd32(m, a2 + 0x2Cu);                                  /* 0x033044 movea.l $2c(a2),a1 */
        r->a[1] = a1;
        if ((int8_t)rd8(m, a1 + 1u) < 0) {                         /* 0x033048..0x03304C tst.b $1(a1) ; bmi.w $32f1c */
            if (rd16(m, a2 + 0x0138u) == 0u ||                     /* 0x032F1C..0x032F20 tst.w $138(a2) ; beq.w $30fbc */
                (r->d[6] & 0x20000000u) == 0u) {                   /* 0x032F24..0x032F28 btst.b #$1d,d6 ; beq.w $30fbc */
                return 0;                                          /* exits to 0x030FBC (stack untouched) */
            }
            /* 0x032F2C (no capture reaches it yet, not counted) -> 0x02A770 / 0x02A8A2 -> 0x000A86 */
            return -1;
        }
        /* 0x033050 (no capture reaches it yet, not counted) -> 0x02A96A -> 0x02A8A2 */
        return -1;
    }

    /* 0x032FE0 (no capture reaches it yet, not counted) -> 0x02AA50 -> 0x02A8A2 */
    return -1;
}
