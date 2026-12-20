/* ROM 0x02E3E0: AI decision routine checking Kk_02AE04, distance D2, opponent A3+0x58, PRNG Kk_001FFA, and sub-object flags; dispatches to Kk_02A96A (yields at 0x000A86), Kk_02A770 + 0x02A8A2 (yields at 0x000A86), 0x02E83E, or 0x02E3C4. */
#include "kk_auto.h"

static int s_yield_02A96A(const f3mem_t *m, f3regs_t *r, uint16_t anim, uint32_t ret_pc)
{
    r->d[0] = set_word(r->d[0], anim);                             /* move.w #anim, d0 */
    push_long(m, r, ret_pc);                                       /* jsr $2a96a.l */
    r->pc = 0x0002A96Au;
    return Kk_02A96A(m, r);
}

static int s_check_02E41C(const f3mem_t *m, f3regs_t *r, uint16_t anim, uint32_t ret_pc)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t p1 = rd32(m, a3 + 0x2Cu);
    uint32_t p2 = rd32(m, a3 + 0x30u);

    if ((int8_t)rd8(m, p1 + 1u) < 0 || (int8_t)rd8(m, p2 + 1u) < 0) { /* tst.b ([$2c,a3],$1) / tst.b ([$30,a3],$1) */
        wr16(m, a2 + 0x58u, 0u);                                   /* 0x02E4AC clr.w $58(a2) */
        push_long(m, r, 0x0002E4B6u);                              /* 0x02E4B0 jsr $2a770.l */
        if (Kk_02A770(m, r) < 0) {
            return -1;
        }
        push_long(m, r, 0x0002E4BCu);                              /* 0x02E4B6 jsr $2a8a2.l */
        push_word(m, r, 1u);                                       /* 0x02A8A2 move.w #$1, -(a7) */
        push_long(m, r, 0x0002A8AAu);                              /* 0x02A8A6 jsr $a86.w */
        r->pc = 0x00000A86u;
        return 0;
    }

    return s_yield_02A96A(m, r, anim, ret_pc);
}

int Kk_02E3E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint16_t d2w = (uint16_t)r->d[2];

    push_long(m, r, 0x0002E3E6u);                                  /* 0x02E3E0 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x02E3E6 beq.w $2e83e */
        r->pc = 0x0002E83Eu;
        return 0;                                                  /* 0x02E83E (stack untouched) */
    }

    if (d2w <= 0x0070u) {                                          /* 0x02E3EA cmpi.w #$70, d2 / 0x02E3EE bls.b $2e44e */
        push_long(m, r, 0x0002E452u);                              /* 0x02E44E jsr $1ffa.w */
        if (Kk_001FFA(m, r) < 0) {
            return -1;
        }
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));     /* 0x02E452 andi.w #$3, d0 */
        if ((uint16_t)r->d[0] == 0u) {                             /* 0x02E456 beq.b $2e486 */
            return s_check_02E41C(m, r, 0x0039u, 0x0002E4A8u);     /* 0x02E486..0x02E4A2 */
        }
        if ((uint16_t)r->d[0] != 3u) {                             /* 0x02E458 cmpi.w #$3, d0 / 0x02E45C bne.w $2e3c4 */
            r->pc = 0x0002E3C4u;
            return 0;                                              /* 0x02E3C4 (stack untouched) */
        }
        /* 0x02E460..0x02E47C (no capture reaches it yet, not counted) */
        return s_check_02E41C(m, r, 0x002Eu, 0x0002E482u);
    }

    if (rd16(m, a3 + 0x58u) == 0x001Cu) {                          /* 0x02E3F0 cmpi.w #$1c, $58(a3) / 0x02E3F6 beq.b $2e442 */
        /* 0x02E442..0x02E44C (no capture reaches it yet, not counted) */
        push_long(m, r, 0x0002E446u);                              /* 0x02E442 jsr $1ffa.w */
        if (Kk_001FFA(m, r) < 0) {
            return -1;
        }
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));     /* 0x02E446 andi.w #$3, d0 */
        if ((uint16_t)r->d[0] == 0u) {                             /* 0x02E44A bne.b $2e404 / 0x02E44C bra.b $2e486 */
            return s_check_02E41C(m, r, 0x0039u, 0x0002E4A8u);
        }
        goto L_02E404;
    }

    if (d2w >= 0x0094u) {                                          /* 0x02E3F8 cmpi.w #$94, d2 / 0x02E3FC bcs.b $2e41c */
        push_long(m, r, 0x0002E402u);                              /* 0x02E3FE jsr $1ffa.w */
        if (Kk_001FFA(m, r) < 0) {
            return -1;
        }
        if ((int16_t)(uint16_t)r->d[0] >= 0) {                     /* 0x02E402 bmi.b $2e41c */
L_02E404:
            if (rd16(m, rd32(m, a2 + 0x30u) + 0x5Au) == 0u) {      /* 0x02E404 tst.w ([$30,a2],$5a) / 0x02E40C bne.b $2e41c */
                return s_yield_02A96A(m, r, 0x0043u, 0x0002E418u); /* 0x02E40E..0x02E412 */
            }
        }
    }

    return s_check_02E41C(m, r, 0x002Eu, 0x0002E43Eu);             /* 0x02E41C..0x02E438 */
}
