/* ROM 0x03963E: AI projectile-response setup; compute thresholds D4.w/D5.w from Kk_02ADD8 (+0x10 if A3+0x56 == 0xA) and exit to 0x038EBA when neither projectile slot has bit 7 set. */
#include "kk_auto.h"

int Kk_03963E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint16_t d4w, d5w;

    if (rd16(m, a3 + 0x56u) == 0x000Au) {                          /* 0x03963E..0x039644 cmpi.w #$a,$56(a3) ; beq.w $396f4 */
        push_long(m, r, 0x000396FAu);                              /* 0x0396F4 jsr $2add8.l */
        if (Kk_02ADD8(m, r) < 0) {
            return -1;
        }
        d4w = (uint16_t)r->d[0];                                   /* 0x0396FA move.w d0,d4 */
        d4w = (uint16_t)(d4w + 0x0010u);                           /* 0x0396FC addi.w #$10,d4 */
        r->d[4] = set_word(r->d[4], d4w);
        d5w = (uint16_t)(d4w - 4u);                                /* 0x039700..0x039702 move.w d4,d5 ; subq.w #4,d5 */
        r->d[5] = set_word(r->d[5], d5w);

        if ((rd8(m, rd32(m, a3 + 0x2Cu) + 1u) & 0x80u) != 0u) {    /* 0x039704..0x03970C tst.b ([$2c,a3],$1) ; bmi.b $3971a */
            /* 0x03971A..0x03975E (no capture reaches it yet, not counted) -> 0x02ACB4 / 0x02A8A2 / 0x02AAB8 (task yield) */
            return -1;
        }
        if ((rd8(m, rd32(m, a3 + 0x30u) + 1u) & 0x80u) != 0u) {    /* 0x03970E..0x039716 tst.b ([$30,a3],$1) ; bpl.w $38eba */
            /* 0x03971A..0x03975E (no capture reaches it yet, not counted) -> 0x02ACB4 / 0x02A8A2 / 0x02AAB8 (task yield) */
            return -1;
        }
        return 0;                                                  /* 0x039716 bpl.w $38eba (stack untouched) */
    }

    push_long(m, r, 0x0003964Eu);                                  /* 0x039648 jsr $2add8.l */
    if (Kk_02ADD8(m, r) < 0) {
        return -1;
    }
    d4w = (uint16_t)r->d[0];                                       /* 0x03964E move.w d0,d4 */
    r->d[4] = set_word(r->d[4], d4w);
    d5w = (uint16_t)(d4w - 4u);                                    /* 0x039650..0x039652 move.w d4,d5 ; subq.w #4,d5 */
    r->d[5] = set_word(r->d[5], d5w);

    if ((rd8(m, rd32(m, a3 + 0x2Cu) + 1u) & 0x80u) != 0u) {        /* 0x039654..0x03965C tst.b ([$2c,a3],$1) ; bmi.b $3966a */
        /* 0x03966A..0x0396F0 (no capture reaches it yet, not counted) -> 0x02ACB4 / 0x02A8A2 / 0x02AAB8 / 0x02A96A / 0x02AA22 / 0x02A9E0 (task yield) */
        return -1;
    }
    if ((rd8(m, rd32(m, a3 + 0x30u) + 1u) & 0x80u) != 0u) {        /* 0x03965E..0x039666 tst.b ([$30,a3],$1) ; bpl.w $38eba */
        /* 0x03966A..0x0396F0 (no capture reaches it yet, not counted) -> 0x02ACB4 / 0x02A8A2 / 0x02AAB8 / 0x02A96A / 0x02AA22 / 0x02A9E0 (task yield) */
        return -1;
    }
    return 0;                                                      /* 0x039666 bpl.w $38eba (stack untouched) */
}
