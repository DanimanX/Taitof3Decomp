/* ROM 0x0334D6: return -1 in D0.w if bit 7 of *(A2+0x2C)+1 is clear; otherwise wait via 0x02A8A2 (VBlank task yield). */
#include "kk_auto.h"

int Kk_0334D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[2] + 0x2Cu);                        /* 0x0334D6 movea.l $2c(a2), a1 */

    r->a[1] = a1;
    if ((int8_t)rd8(m, a1 + 1u) >= 0) {                            /* 0x0334DA..0x0334DE tst.b $1(a1) ; bpl.w $334f8 */
        r->d[0] = set_word(r->d[0], 0xFFFFu);                      /* 0x0334F8 move.w #$ffff, d0 */
        r->a[7] += 4u;                                             /* 0x0334FC rts */
        return 0;
    }

    /* 0x0334E2 (no capture reaches it yet, not counted) */
    wr16(m, r->a[2] + 0x58u, 0u);                                  /* 0x0334E2 clr.w $58(a2) */
    /* 0x0334E6 jsr $2a8a2.l -> 0x000A86 (task yield / VBlank wait across frames) */
    return -1;
}
