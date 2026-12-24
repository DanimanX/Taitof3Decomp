/* ROM 0x04D8EC: decrement timer byte A2+1 when pause flags A5+0x5796/0x13A9 are clear, and reload/queue palette task (0x002D50 or 0x002D2C) on zero. */
#include "kk_auto.h"

int Kk_04D8EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a2 = r->a[2];
    uint32_t a0;
    uint8_t cnt;
    uint16_t val;

    if (rd8(m, a5 + 0x5796u) != 0u || (rd8(m, a5 + 0x13A9u) & 1u) != 0u) { /* 0x04D8EC..0x04D8F8 */
        r->a[7] += 4u;                                             /* 0x04D904 rts */
        return 0;
    }

    a0 = rd32(m, a2 - 8u);                                         /* 0x04D8FA movea.l -$8(a2),a0 */
    r->a[0] = a0;
    cnt = (uint8_t)(rd8(m, a2 + 1u) - 1u);                         /* 0x04D8FE subq.b #$1,$1(a2) */
    wr8(m, a2 + 1u, cnt);
    if (cnt != 0u) {                                               /* 0x04D902 beq.b $4d8d6 */
        r->a[7] += 4u;                                             /* 0x04D904 rts */
        return 0;
    }

    r->a[1] = rd32(m, a0);                                         /* 0x04D8D8 movea.l (a0),a1 */
    r->d[0] = (uint32_t)rd16(m, a0 + 4u);                          /* 0x04D8D6..0x04D8DA moveq #0,d0 ; move.w $4(a0),d0 */
    val = rd16(m, a0 + 6u);                                        /* 0x04D8DE move.w $6(a0),(a2) */
    wr16(m, a2, val);
    if ((int16_t)val >= 0) {                                       /* 0x04D8E2 bmi.b $4d8e8 */
        return Kk_002D50(m, r);                                    /* 0x04D8E4 jmp $2d50.w */
    }
    return Kk_002D2C(m, r);                                       /* 0x04D8E8 jmp $2d2c.w */
}
