/* ROM 0x04E80E: initialize 4 floating/falling background object slots at A2+4, spawn first slot from A5+0x5E9A, arm handler at A2-0x0C to 0x04E8EE, and fall through to Kk_04E8EE. */
#include "kk_auto.h"

static uint32_t divs_w_04E80E(int32_t num, int16_t den, uint32_t orig)
{
    if (den == 0) {
        return orig;
    }
    int32_t q = num / (int32_t)den;
    int32_t rem = num % (int32_t)den;
    if (q < -32768 || q > 32767) {
        return orig;
    }
    return ((uint32_t)(uint16_t)(int16_t)rem << 16) | (uint16_t)(int16_t)q;
}

int Kk_04E80E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a4;
    uint32_t d0, d2, d7;
    uint16_t d0w, d2w;
    int found = 0;

    wr16(m, a2 - 4u, 0x005Cu);                                     /* 0x04E80E move.w #$5c, -$4(a2) */
    wr16(m, a2, 0u);                                               /* 0x04E814 clr.w (a2) */
    wr8(m, a2 + 2u, 0u);                                           /* 0x04E816 sf.b $2(a2) */
    wr8(m, a2 + 2u, 0u);                                           /* 0x04E81A sf.b $2(a2) */

    d7 = 3u;                                                       /* 0x04E81E moveq #$3, d7 */
    d0 = 0xFFFFFFFFu;                                              /* 0x04E820 moveq #$ff, d0 */
    a4 = a2 + 4u;                                                  /* 0x04E822 lea.l $4(a2), a4 */
    do {
        wr16(m, a4, (uint16_t)d0);                                 /* 0x04E826 move.w d0, (a4) */
        wr16(m, a4 + 0x0Eu, 0x0F28u);                              /* 0x04E828 move.w #$f28, $e(a4) */
        a4 += 0x16u;                                               /* 0x04E82E lea.l $16(a4), a4 */
        d7 = set_word(d7, (uint16_t)(d7 - 1u));                    /* 0x04E832 dbra d7, $4e826 */
    } while ((uint16_t)d7 != 0xFFFFu);

    wr8(m, a2 + 2u, 4u);                                           /* 0x04E836 move.b #$4, $2(a2) */
    d0 = 3u;                                                       /* 0x04E83C moveq #$3, d0 */
    a4 = a2 + 4u;                                                  /* 0x04E83E lea.l $4(a2), a4 */
    do {
        if ((int16_t)rd16(m, a4) < 0) {                            /* 0x04E842 tst.w (a4) / 0x04E844 bmi.b $4e852 */
            found = 1;
            break;
        }
        /* 0x04E846..0x04E84E (no capture reaches it yet, not counted) */
        a4 += 0x16u;                                               /* 0x04E846 lea.l $16(a4), a4 */
        d0 = set_word(d0, (uint16_t)(d0 - 1u));                    /* 0x04E84A dbra d0, $4e842 */
    } while ((uint16_t)d0 != 0xFFFFu);

    d2 = r->d[2];
    if (found) {
        wr16(m, a4, 0u);                                           /* 0x04E852 clr.w (a4) */
        d2w = (uint16_t)(rd16(m, a5 + 0x5E9Au) & 0x001Fu);         /* 0x04E854..0x04E858 */
        if ((rd8(m, a2 + 2u) & 1u) != 0u) {                        /* 0x04E85C..0x04E862 (no capture reaches it yet, not counted) */
            d2w = (uint16_t)(d2w + 0x0060u);                       /* 0x04E864 addi.w #$60, d2 */
        }
        d2w = (uint16_t)(d2w + 0x0100u);                           /* 0x04E868 addi.w #$100, d2 */
        wr16(m, a4 + 2u, d2w);                                     /* 0x04E86C move.w d2, $2(a4) */
        d2 = (uint32_t)((int32_t)(int16_t)d2w * (int32_t)(int16_t)0xFF50u); /* 0x04E870 muls.w #$ff50, d2 */
        d2 = d2 - 0x00017000u;                                     /* 0x04E874 subi.l #$17000, d2 */
        wr32(m, a4 + 4u, d2);                                      /* 0x04E87A move.l d2, $4(a4) */

        d0 = rd32(m, a5 + 0x5E9Au);                                /* 0x04E87E move.l $5e9a(a5), d0 */
        d0 = (d0 & 0x00001FFFu) + 0x00004000u;                     /* 0x04E882..0x04E888 */
        wr32(m, a4 + 8u, d0);                                      /* 0x04E88E move.l d0, $8(a4) */
        wr16(m, a4 + 0x10u, 0x0500u);                              /* 0x04E892 move.w #$500, $10(a4) */
        wr16(m, a4 + 0x12u, 0xFE00u);                              /* 0x04E898 move.w #$fe00, $12(a4) */

        d0w = (uint16_t)((rd16(m, a5 + 0x5E9Au) & 0x000Fu) + 0x002Cu); /* 0x04E89E..0x04E8A6 */
        wr16(m, a4 + 0x14u, d0w);                                  /* 0x04E8AA move.w d0, $14(a4) */
        wr16(m, a4 + 0x0Eu, 0x0F28u);                              /* 0x04E8AE move.w #$f28, $e(a4) */

        d0 = divs_w_04E80E(0x00010000, (int16_t)rd16(m, a4 + 2u), 0x00010000u); /* 0x04E8B4..0x04E8BA */
        d0w = (uint16_t)((0u - (uint16_t)d0) + 0x0100u);           /* 0x04E8BE..0x04E8C0 */
        d0 = set_word(d0, d0w);
        wr8(m, a4 + 0x0Cu, (uint8_t)d0w);                          /* 0x04E8C4 move.b d0, $c(a4) */
        wr8(m, a4 + 0x0Du, (uint8_t)d0w);                          /* 0x04E8C8 move.b d0, $d(a4) */
    }

    d0w = (uint16_t)(rd16(m, a5 + 0x5E9Bu) & 0x01FFu);             /* 0x04E8CC..0x04E8D0 */
    if ((rd8(m, a2 + 2u) & 1u) != 0u) {                            /* 0x04E8D4..0x04E8DA (no capture reaches it yet, not counted) */
        d0w &= 0x007Fu;                                            /* 0x04E8DC andi.w #$7f, d0 */
    }
    d0w = (uint16_t)(d0w + 0x000Fu);                               /* 0x04E8E0 addi.w #$f, d0 */
    d0 = set_word(d0, d0w);
    wr16(m, a2, d0w);                                              /* 0x04E8E4 move.w d0, (a2) */
    wr32(m, a2 - 0x0Cu, 0x0004E8EEu);                              /* 0x04E8E6 move.l #$4e8ee, -$c(a2) */

    r->d[0] = d0;
    r->d[2] = d2;
    r->d[7] = d7;
    r->a[4] = a4;
    return Kk_04E8EE(m, r);                                        /* 0x04E8EE fall through */
}
