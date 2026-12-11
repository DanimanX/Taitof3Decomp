/* ROM 0x055904: initialize boss/turret object at A4 (setup palettes/tilemaps
 * via 0x002C50/0x002CCA, reset hitboxes and timers), run initial countdown tick,
 * and tail-jump to 0x05720C to update positions and emit sprites. */
#include "gl_auto.h"

static inline uint32_t divs_w(uint32_t dn, uint16_t src)
{
    int16_t dv = (int16_t)src;
    int32_t num = (int32_t)dn;
    int32_t q, rem;
    if (dv == 0)
        return dn;
    q = num / dv;
    rem = num % dv;
    if (q < -32768 || q > 32767)
        return dn;
    return ((uint32_t)(uint16_t)(int16_t)rem << 16) | (uint16_t)(int16_t)q;
}

/* ROM 0x05720C: project boss parts and emit sprites via 0x029A60 / 0x057AAA / 0x057B56. */
static int sub_05720C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t w;
    uint8_t b;

    /* 0x05720C addq.b #$1, $274(a4) */
    b = (uint8_t)(rd8(m, a4 + 0x274u) + 1u);
    wr8(m, a4 + 0x274u, b);
    /* 0x057210 move.w #$9e, d0 ; btst.b #$0, $274(a4) ; beq.b $57220 ; move.w #$a2, d0 */
    w = (b & 1u) ? 0x00A2u : 0x009Eu;
    r->d[0] = set_word(r->d[0], w);
    /* 0x057220 move.w d0, $276(a4) */
    wr16(m, a4 + 0x276u, w);

    /* 0x057224 tst.b $10c(a4) ; beq.b $57282 */
    if (rd8(m, a4 + 0x10Cu) != 0u) {
        return -1; /* 0x05722A..0x057280 (no capture reaches it yet, not counted) */
    }

    /* 0x057282 move.l #$12000, d1 ; move.l $10(a4), d0 ; asr.l #8, d0 ; andi.l #$ffff, d0 ; addi.w #$100, d0 ; divs.w d0, d1 */
    r->d[1] = 0x00012000u;
    r->d[0] = ((uint32_t)((int32_t)rd32(m, a4 + 0x10u) >> 8)) & 0x0000FFFFu;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0100u));
    r->d[1] = divs_w(r->d[1], (uint16_t)r->d[0]);

    /* 0x05729A move.w #$100, d4 ; sub.w d1, d4 ; bpl.b $572a4 ; moveq #0, d4 */
    w = (uint16_t)(0x0100u - (uint16_t)r->d[1]);
    if ((int16_t)w < 0) {
        r->d[4] = 0u;
    } else {
        r->d[4] = set_word(r->d[4], w);
    }
    /* 0x0572A4 move.w d4, $44(a4) */
    wr16(m, a4 + 0x44u, (uint16_t)r->d[4]);

    /* 0x0572A8..0572C6: screen X/Y projection */
    r->d[0] = rd32(m, a4 + 8u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = (uint32_t)((int32_t)rd32(m, a4 + 0x10u) >> 8);
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0100u));
    r->d[0] -= rd32(m, a5 - 0x2968u);
    r->d[0] = divs_w(r->d[0], (uint16_t)r->d[2]);
    r->d[1] = divs_w(r->d[1], (uint16_t)r->d[2]);
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);

    /* 0x0572CA move.l $10(a4), d2 ; move.w $46(a4), d3 ; moveq #0, d5 ; lea $c1cce.l, a0 ; jsr $29a60.l */
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
    r->d[5] = 0u;
    r->a[0] = 0x000C1CCEu;
    push_long(m, r, 0x000572E0u);
    if (Gl_029A60(m, r) < 0)
        return -1;

    /* 0x0572E0 tst.b $62(a4) ; beq.w $5736c */
    if (rd8(m, a4 + 0x62u) != 0u) {
        return -1; /* 0x0572E8..0x05736A (no capture reaches it yet, not counted) */
    }

    /* 0x05736C tst.b $c7(a4) ; bne.w $5745e */
    if (rd8(m, a4 + 0xC7u) == 0u) {
        /* 0x057374 tst.b $62(a4) ; bne.b $573be ; tst.b $118(a4) ; bne.b $573be */
        if (rd8(m, a4 + 0x62u) == 0u && rd8(m, a4 + 0x118u) == 0u) {
            return -1; /* 0x057380..0x0573BA (no capture reaches it yet, not counted) */
        }
        /* 0x0573BE moveq #0, d5 ; move.w $46(a4), d3 ; tst.w -$5ce4(a5) ; bne.b $573da */
        r->d[5] = 0u;
        r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
        if (rd16(m, a5 - 0x5CE4u) == 0u) {
            /* 0x0573CA move.w $92(a4), d0 ; bmi.b $573da ; subq.w #1, d0 ; move.w d0, $92(a4) ; bmi.b $573da ; moveq #2, d3 */
            w = rd16(m, a4 + 0x92u);
            r->d[0] = set_word(r->d[0], w);
            if ((int16_t)w >= 0) {
                w = (uint16_t)(w - 1u);
                r->d[0] = set_word(r->d[0], w);
                wr16(m, a4 + 0x92u, w);
                if ((int16_t)w >= 0) {
                    r->d[3] = 2u;
                }
            }
        }
        /* 0x0573DA tst.l $10(a4) ; bne.b $57408 */
        if (rd32(m, a4 + 0x10u) == 0u) {
            return -1; /* 0x0573E0..0x057406 (no capture reaches it yet, not counted) */
        }
        /* 0x057408 moveq #5, d6 ; moveq #0, d7 ; lea $c22e6.l, a0 ; jsr $57aaa(pc) */
        r->d[6] = 5u;
        r->d[7] = 0u;
        r->a[0] = 0x000C22E6u;
        push_long(m, r, 0x00057416u);
        if (Gl_057AAA(m, r) < 0)
            return -1;

        /* 0x057416 tst.b $118(a4) ; bne.b $5745e */
        if (rd8(m, a4 + 0x118u) == 0u) {
            return -1; /* 0x05741C..0x05745C (no capture reaches it yet, not counted) */
        }
    }

    /* 0x05745E tst.b $c6(a4) ; bne.w $5754e */
    if (rd8(m, a4 + 0xC6u) == 0u) {
        /* 0x057466 tst.b $62(a4) ; bne.b $574b0 ; tst.b $118(a4) ; bne.b $574b0 */
        if (rd8(m, a4 + 0x62u) == 0u && rd8(m, a4 + 0x118u) == 0u) {
            return -1; /* 0x057472..0x0574AE (no capture reaches it yet, not counted) */
        }
        /* 0x0574B0 moveq #0, d5 ; move.w $46(a4), d3 ; tst.w -$5ce4(a5) ; bne.b $574cc */
        r->d[5] = 0u;
        r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
        if (rd16(m, a5 - 0x5CE4u) == 0u) {
            w = rd16(m, a4 + 0x90u);
            r->d[0] = set_word(r->d[0], w);
            if ((int16_t)w >= 0) {
                w = (uint16_t)(w - 1u);
                r->d[0] = set_word(r->d[0], w);
                wr16(m, a4 + 0x90u, w);
                if ((int16_t)w >= 0) {
                    r->d[3] = 2u;
                }
            }
        }
        /* 0x0574CC tst.l $10(a4) ; bne.b $574fa */
        if (rd32(m, a4 + 0x10u) == 0u) {
            return -1; /* 0x0574D2..0x0574F8 (no capture reaches it yet, not counted) */
        }
        /* 0x0574FA moveq #6, d6 ; moveq #0, d7 ; lea $c22ec.l, a0 ; jsr $57aaa(pc) */
        r->d[6] = 6u;
        r->d[7] = 0u;
        r->a[0] = 0x000C22ECu;
        push_long(m, r, 0x00057508u);
        if (Gl_057AAA(m, r) < 0)
            return -1;

        /* 0x057508 tst.b $118(a4) ; bne.b $5754e */
        if (rd8(m, a4 + 0x118u) == 0u) {
            return -1; /* 0x05750E..0x05754C (no capture reaches it yet, not counted) */
        }
    }

    /* 0x05754E tst.b $62(a4) ; beq.w $5767c */
    if (rd8(m, a4 + 0x62u) != 0u) {
        return -1; /* 0x057556..0x05767A (no capture reaches it yet, not counted) */
    }

    /* 0x05767C cmpi.b #$2, $c5(a4) ; beq.w $576d2 */
    if (rd8(m, a4 + 0xC5u) != 2u) {
        /* 0x057686 move.w $46(a4), d3 ; tst.w -$5ce4(a5) ; bne.b $576be */
        r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
        if (rd16(m, a5 - 0x5CE4u) == 0u) {
            /* 0x057690 tst.b $62(a4) ; bne.b $576be ; tst.b $118(a4) ; bne.b $576aa */
            if (rd8(m, a4 + 0x62u) == 0u) {
                if (rd8(m, a4 + 0x118u) == 0u) {
                    return -1; /* 0x05769C..0x0576A6 (no capture reaches it yet, not counted) */
                }
                /* 0x0576AA move.w $46(a4), d3 ; move.w $82(a4), d0 ; bmi.b $576be */
                r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
                w = rd16(m, a4 + 0x82u);
                r->d[0] = set_word(r->d[0], w);
                if ((int16_t)w >= 0) {
                    w = (uint16_t)(w - 1u);
                    r->d[0] = set_word(r->d[0], w);
                    wr16(m, a4 + 0x82u, w);
                    if ((int16_t)w >= 0) {
                        r->d[3] = 2u;
                    }
                }
            }
        }
        /* 0x0576BE moveq #0, d5 ; move.b $c5(a4), d5 ; moveq #8, d6 ; moveq #1, d7 ; lea $c22f2.l, a0 ; jsr $57b56(pc) */
        r->d[5] = (uint32_t)rd8(m, a4 + 0xC5u);
        r->d[6] = 8u;
        r->d[7] = 1u;
        r->a[0] = 0x000C22F2u;
        push_long(m, r, 0x000576D2u);
        if (Gl_057B56(m, r) < 0)
            return -1;
    }

    /* 0x0576D2 cmpi.b #$2, $c4(a4) ; beq.w $57728 */
    if (rd8(m, a4 + 0xC4u) != 2u) {
        r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
        if (rd16(m, a5 - 0x5CE4u) == 0u) {
            if (rd8(m, a4 + 0x62u) == 0u) {
                if (rd8(m, a4 + 0x118u) == 0u) {
                    return -1; /* 0x0576F2..0x0576FC (no capture reaches it yet, not counted) */
                }
                r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
                w = rd16(m, a4 + 0x80u);
                r->d[0] = set_word(r->d[0], w);
                if ((int16_t)w >= 0) {
                    w = (uint16_t)(w - 1u);
                    r->d[0] = set_word(r->d[0], w);
                    wr16(m, a4 + 0x80u, w);
                    if ((int16_t)w >= 0) {
                        r->d[3] = 2u;
                    }
                }
            }
        }
        /* 0x057714 moveq #0, d5 ; move.b $c4(a4), d5 ; moveq #9, d6 ; moveq #1, d7 ; lea $c22fe.l, a0 ; jsr $57b56(pc) */
        r->d[5] = (uint32_t)rd8(m, a4 + 0xC4u);
        r->d[6] = 9u;
        r->d[7] = 1u;
        r->a[0] = 0x000C22FEu;
        push_long(m, r, 0x00057728u);
        if (Gl_057B56(m, r) < 0)
            return -1;
    }

    /* 0x057728 move.w $2ba(a4), d3 ; tst.b $118(a4) ; bne.b $57772 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x2BAu));
    if (rd8(m, a4 + 0x118u) == 0u) {
        return -1; /* 0x057732..0x057770 (no capture reaches it yet, not counted) */
    }

    /* 0x057772 move.w $b2(a4), d5 ; asr.w #7, d5 ; addq.w #2, d5 ; andi.w #3, d5 */
    w = (uint16_t)(((int16_t)rd16(m, a4 + 0xB2u) >> 7) + 2) & 3u;
    r->d[5] = set_word(r->d[5], w);
    /* 0x05777E moveq #1, d7 ; moveq #$a, d6 ; lea $c230a.l, a0 ; jsr $57aaa(pc) */
    r->d[7] = 1u;
    r->d[6] = 0x0Au;
    r->a[0] = 0x000C230Au;
    push_long(m, r, 0x0005778Cu);
    if (Gl_057AAA(m, r) < 0)
        return -1;

    /* 0x05778C tst.b $118(a4) ; bne.b $577cc */
    if (rd8(m, a4 + 0x118u) == 0u) {
        return -1; /* 0x057792..0x0577CA (no capture reaches it yet, not counted) */
    }

    /* 0x0577CC tst.b $6a(a4) ; bne.w $57a78 */
    if (rd8(m, a4 + 0x6Au) == 0u) {
        /* 0x0577D4..0577FE */
        r->d[0] = rd32(m, a4 + 8u);
        r->d[1] = rd32(m, a4 + 0x0Cu) + 0x1000u;
        r->d[2] = (uint32_t)((int32_t)(rd32(m, a4 + 0x10u) + 0x1400u) >> 8);
        r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0100u));
        r->d[0] -= rd32(m, a5 - 0x2968u);
        r->d[0] = divs_w(r->d[0], (uint16_t)r->d[2]);
        r->d[1] = divs_w(r->d[1], (uint16_t)r->d[2]);
        wr16(m, a4 + 0x13Cu, (uint16_t)r->d[0]);
        wr16(m, a4 + 0x13Eu, (uint16_t)r->d[1]);

        /* 0x057802..05782C */
        r->d[0] = rd32(m, a4 + 8u);
        r->d[1] = rd32(m, a4 + 0x0Cu) + 0x1000u;
        r->d[2] = (uint32_t)((int32_t)(rd32(m, a4 + 0x10u) + 0x1F00u) >> 8);
        r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0100u));
        r->d[0] -= rd32(m, a5 - 0x2968u);
        r->d[0] = divs_w(r->d[0], (uint16_t)r->d[2]);
        r->d[1] = divs_w(r->d[1], (uint16_t)r->d[2]);
        wr16(m, a4 + 0x140u, (uint16_t)r->d[0]);
        wr16(m, a4 + 0x142u, (uint16_t)r->d[1]);

        /* 0x057830 move.w #$100, d6 ; sub.w $44(a4), d6 ; muls.w #$30, d6 ; asr.w #8, d6 */
        {
            int16_t d6w = (int16_t)(0x0100u - rd16(m, a4 + 0x44u));
            int32_t prod = (int32_t)d6w * 0x30;
            r->d[6] = set_word(r->d[6], (uint16_t)(int16_t)((int16_t)prod >> 8));
        }

        /* 0x05783E move.w $b0(a4), d0 ; andi.w #$7f8, d0 ; seq.b $119(a4) */
        w = rd16(m, a4 + 0xB0u) & 0x07F8u;
        r->d[0] = set_word(r->d[0], w);
        wr8(m, a4 + 0x119u, (w == 0u) ? 0xFFu : 0x00u);

        /* 0x05784A moveq #0, d0 ; tst.b $118(a4) ; bne.b $57856 ; move.w $120(a4), d0 */
        r->d[0] = 0u;
        if (rd8(m, a4 + 0x118u) == 0u) {
            r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x120u));
        }
        /* 0x057856 add.w d0, $b0(a4) ; andi.w #$7ff, $b0(a4) */
        wr16(m, a4 + 0xB0u, (uint16_t)(rd16(m, a4 + 0xB0u) + (uint16_t)r->d[0]) & 0x07FFu);
        /* 0x057860 add.w d0, d0 ; sub.w d0, $b2(a4) ; andi.w #$7ff, $b2(a4) */
        w = (uint16_t)((uint16_t)r->d[0] << 1);
        r->d[0] = set_word(r->d[0], w);
        wr16(m, a4 + 0xB2u, (uint16_t)(rd16(m, a4 + 0xB2u) - w) & 0x07FFu);

        /* 0x05786C moveq #0, d7 ; lea $160(a4), a3 */
        r->d[7] = 0u;
        r->a[3] = a4 + 0x160u;

        for (;;) {
            int16_t d7w = (int16_t)(uint16_t)r->d[7];
            uint16_t b0 = rd16(m, a4 + 0xB0u);
            uint16_t b2 = rd16(m, a4 + 0xB2u);
            uint16_t d5w, d1w;
            int32_t s;

            /* 0x057872..05788C */
            r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
            d5w = (uint16_t)(((int16_t)b0 >> 4) & 0x7F) >> 4;
            d1w = (uint16_t)((d7w >> 4) & 0x38);
            d5w = (uint16_t)(d5w + d1w);
            r->d[1] = set_word(r->d[1], d1w);
            r->d[5] = set_word(r->d[5], d5w);
            wr16(m, r->a[3], d5w);

            /* 0x05788E..0578A8 */
            r->d[0] = set_word(r->d[0], (uint16_t)(((int16_t)b0 >> 4) + d7w) & 0x03FFu);
            push_long(m, r, 0x000578A0u);
            if (Gl_00A3F6(m, r) < 0)
                return -1;
            s = ((int32_t)r->d[0] >> 6);
            s = (int32_t)(int16_t)r->d[6] * (int16_t)s;
            s >>= 8;
            r->d[0] = (uint32_t)s;
            r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)s + rd16(m, a4 + 0x13Eu)));

            /* 0x0578AC..0578E6 */
            r->d[0] = set_word(r->d[0], (uint16_t)(((int16_t)b0 >> 4) + d7w) & 0x03FFu);
            push_long(m, r, 0x000578BEu);
            if (Gl_00A454(m, r) < 0)
                return -1;
            s = ((int32_t)r->d[0] >> 6);
            s = (int32_t)(int16_t)r->d[6] * (int16_t)s;
            s >>= 8;
            r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)s + rd16(m, a4 + 0x13Cu)));
            r->d[2] = rd32(m, a4 + 0x10u) + 0x1400u;
            r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x44u));
            r->a[0] = 0x000C1CE6u;
            push_long(m, r, r->a[3]);
            push_long(m, r, r->d[7]);
            push_long(m, r, r->d[6]);
            push_long(m, r, 0x000578E6u);
            if (Gl_029A60(m, r) < 0)
                return -1;
            r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;
            r->d[7] = rd32(m, r->a[7]); r->a[7] += 4u;
            r->a[3] = rd32(m, r->a[7]); r->a[7] += 4u;

            /* 0x0578EA tst.b $62(a4) ; beq.w $57968 */
            if (rd8(m, a4 + 0x62u) != 0u) {
                return -1; /* 0x0578F2..0x057964 (no capture reaches it yet, not counted) */
            }

            /* 0x057968..057986 */
            d7w = (int16_t)(uint16_t)r->d[7];
            r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
            d5w = (uint16_t)(((int16_t)b2 >> 4) & 0x7F) >> 4;
            d1w = (uint16_t)((d7w >> 4) & 0x38);
            d5w = (uint16_t)(d5w + d1w);
            r->d[1] = set_word(r->d[1], d1w);
            r->d[5] = set_word(r->d[5], d5w);
            wr16(m, r->a[3] + 0x80u, d5w);

            /* 0x057986..0579A4 */
            r->d[0] = set_word(r->d[0], (uint16_t)(((int16_t)b2 >> 4) + d7w) & 0x03FFu);
            push_long(m, r, 0x00057998u);
            if (Gl_00A3F6(m, r) < 0)
                return -1;
            s = ((int32_t)r->d[0] >> 6);
            s = (int32_t)(int16_t)r->d[6] * (int16_t)s;
            s >>= 8;
            r->d[0] = (uint32_t)s;
            r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)s + rd16(m, a4 + 0x142u)));

            /* 0x0579A4..0579DE */
            r->d[0] = set_word(r->d[0], (uint16_t)(((int16_t)b2 >> 4) + d7w) & 0x03FFu);
            push_long(m, r, 0x000579B6u);
            if (Gl_00A454(m, r) < 0)
                return -1;
            s = ((int32_t)r->d[0] >> 6);
            s = (int32_t)(int16_t)r->d[6] * (int16_t)s;
            s >>= 8;
            r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)s + rd16(m, a4 + 0x140u)));
            r->d[2] = rd32(m, a4 + 0x10u) + 0x1F00u;
            r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x44u));
            r->a[0] = 0x000C1E66u;
            push_long(m, r, r->a[3]);
            push_long(m, r, r->d[7]);
            push_long(m, r, r->d[6]);
            push_long(m, r, 0x000579DEu);
            if (Gl_029A60(m, r) < 0)
                return -1;
            r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;
            r->d[7] = rd32(m, r->a[7]); r->a[7] += 4u;
            r->a[3] = rd32(m, r->a[7]); r->a[7] += 4u;

            /* 0x0579E2 tst.b $62(a4) ; beq.w $57a66 */
            if (rd8(m, a4 + 0x62u) != 0u) {
                return -1; /* 0x0579EA..0x057A62 (no capture reaches it yet, not counted) */
            }

            /* 0x057A66 addi.w #$80, d7 ; adda.l #$10, a3 ; cmpi.w #$400, d7 ; bmi.w $57872 */
            w = (uint16_t)((uint16_t)r->d[7] + 0x0080u);
            r->d[7] = set_word(r->d[7], w);
            r->a[3] += 0x10u;
            if ((int16_t)w >= 0x0400)
                break;
        }
    }

    /* 0x057A78..057A8C */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u);
    r->d[5] = 0u;
    r->d[7] = 1u;
    r->d[6] = 0x0Bu;
    r->a[0] = 0x000C1CD4u;
    push_long(m, r, 0x00057A90u);
    if (Gl_057B56(m, r) < 0)
        return -1;

    /* 0x057A90..057AA4 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u);
    r->d[5] = 0u;
    r->d[7] = 1u;
    r->d[6] = 0x0Bu;
    r->a[0] = 0x000C1CDAu;
    push_long(m, r, 0x00057AA8u);
    if (Gl_057B56(m, r) < 0)
        return -1;

    r->a[7] += 4u;                              /* 0x057AA8 rts */
    return 0;
}

int Gl_055904(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t d3, d4, d5, d6, d7;
    uint16_t w;

    /* 0x055904..05590E */
    r->a[0] = 0x00055666u;
    r->d[0] = set_word(d0, 0x6984u);
    r->d[1] = 0x0Eu;
    push_long(m, r, 0x00055914u);
    if (Gl_002C50(m, r) < 0)
        return -1;

    /* 0x055914..055922 */
    r->a[0] = 0x0005560Cu;
    wr32(m, a4 + 0x294u, r->a[0]);
    r->d[0] = set_word(r->d[0], 0x4784u);
    r->d[1] = 5u;
    push_long(m, r, 0x00055928u);
    if (Gl_002C50(m, r) < 0)
        return -1;

    /* 0x055928..055936 */
    r->a[0] = 0x0005562Au;
    wr32(m, a4 + 0x298u, r->a[0]);
    r->d[0] = set_word(r->d[0], 0x6884u);
    r->d[1] = 5u;
    push_long(m, r, 0x0005593Cu);
    if (Gl_002C50(m, r) < 0)
        return -1;

    /* 0x05593C..05594A */
    r->a[0] = 0x00055648u;
    r->d[0] = set_word(r->d[0], 0x4784u);
    r->d[2] = set_word(r->d[2], 0x00C0u);
    r->d[1] = 5u;
    push_long(m, r, 0x00055950u);
    if (Gl_002CCA(m, r) < 0)
        return -1;

    /* 0x055950..05595E */
    r->a[0] = 0x00055648u;
    r->d[0] = set_word(r->d[0], 0x6884u);
    r->d[2] = set_word(r->d[2], 0x00C0u);
    r->d[1] = 5u;
    push_long(m, r, 0x00055964u);
    if (Gl_002CCA(m, r) < 0)
        return -1;

    /* 0x055964..05596E */
    r->a[0] = 0x000555B2u;
    r->d[0] = set_word(r->d[0], 0x5684u);
    r->d[1] = 0x0Eu;
    push_long(m, r, 0x00055974u);
    if (Gl_002C50(m, r) < 0)
        return -1;

    /* 0x055974..05597E */
    r->a[0] = 0x000555B2u;
    r->d[0] = set_word(r->d[0], 0x5984u);
    r->d[1] = 0x0Eu;
    push_long(m, r, 0x00055984u);
    if (Gl_002C50(m, r) < 0)
        return -1;

    /* 0x055984..05598E */
    r->a[0] = 0x000555B2u;
    r->d[0] = set_word(r->d[0], 0x56C4u);
    r->d[1] = 0x0Eu;
    push_long(m, r, 0x00055994u);
    if (Gl_002C50(m, r) < 0)
        return -1;

    /* 0x055994..05599E */
    r->a[0] = 0x000555D0u;
    r->d[0] = set_word(r->d[0], 0x4844u);
    r->d[1] = 0x0Eu;
    push_long(m, r, 0x000559A4u);
    if (Gl_002C50(m, r) < 0)
        return -1;

    /* 0x0559A4..0559AE */
    r->a[0] = 0x000555EEu;
    r->d[0] = set_word(r->d[0], 0x48C4u);
    r->d[1] = 0x0Eu;
    push_long(m, r, 0x000559B4u);
    if (Gl_002C50(m, r) < 0)
        return -1;

    /* 0x0559B4..055A34 */
    d0 = set_word(r->d[0], 0x0020u);
    wr16(m, a4 + 0x120u, 0u);
    wr16(m, a4 + 0x148u, 0x0020u);
    wr32(m, a4 + 0xC0u, 0u);
    d2 = 0x00000280u;
    wr32(m, a4 + 0x128u, d2);
    wr32(m, a4 + 0x12Cu, d2);
    d0 = set_word(d0, 0x0A80u);
    wr16(m, a4 + 0x66u, 0x0A80u);
    wr32(m, a4 + 0x28u, 0x00003000u);
    wr32(m, a4 + 0x2Cu, 0x00002000u);
    wr16(m, a4 + 0xC4u, 0u);
    wr16(m, a4 + 0xC6u, 0u);
    wr32(m, a4 + 0x10u, 0x00002000u);
    wr32(m, a4 + 0x0Cu, 0x00004000u);
    d0 = rd32(m, a5 - 0x2968u);
    wr32(m, a4 + 8u, d0);
    wr16(m, a4 + 0x150u, 0x0030u);
    wr16(m, a4 + 0x46u, 0x005Au);
    wr16(m, a4 + 0x36u, 0x1A3Fu);
    wr16(m, a4 + 0x98u, 0x117Fu);
    wr16(m, a4 + 0x9Au, 0x117Fu);
    wr16(m, a4 + 0x78u, 0x035Fu);
    wr16(m, a4 + 0x7Au, 0x035Fu);
    wr16(m, a4 + 0xDCu, 0u);

    /* 0x055A38..055B46 */
    d0 = 0u;
    d1 = set_word(r->d[1], 0xFFFFu);
    wr32(m, a4 + 0x130u, 0u);
    wr32(m, a4 + 0x134u, 0u);
    wr16(m, a4 + 0x118u, 0u);
    wr16(m, a4 + 0x62u, 0u);
    wr16(m, a4 + 0x60u, 0u);
    wr16(m, a4 + 0x70u, 0u);
    wr16(m, a4 + 0x74u, 0u);
    wr16(m, a4 + 0x7Cu, 0u);
    wr16(m, a4 + 0x7Eu, 0u);
    wr16(m, a4 + 0x11Cu, 0u);
    wr16(m, a4 + 0x2BCu, 0u);
    wr16(m, a4 + 0x122u, 0u);
    wr16(m, a4 + 0x124u, 0u);
    wr16(m, a4 + 0x14Cu, 0u);
    wr16(m, a4 + 0x14Eu, 0u);
    wr32(m, a4 + 0x158u, 0u);
    wr16(m, a4 + 0x6Au, 0u);
    wr16(m, a4 + 0xD2u, 0u);
    wr16(m, a4 + 0x72u, 0u);
    wr32(m, a4 + 0x2A0u, 0u);
    wr32(m, a4 + 0x2ACu, 0u);
    wr16(m, a4 + 0x272u, 0u);
    wr16(m, a4 + 0x2B2u, 0u);
    wr16(m, a4 + 0x2D0u, 0u);
    wr16(m, a4 + 0x2D2u, 0u);
    wr16(m, a4 + 0x2D4u, 0u);
    wr16(m, a4 + 0x2D6u, 0u);
    wr16(m, a4 + 0x6Cu, 0u);
    wr16(m, a4 + 0x2D8u, 0u);
    wr16(m, a4 + 0x64u, 0xFFFFu);
    wr16(m, a4 + 0x80u, 0xFFFFu);
    wr16(m, a4 + 0x82u, 0xFFFFu);
    wr16(m, a4 + 0xACu, 0xFFFFu);
    wr16(m, a4 + 0x90u, 0xFFFFu);
    wr16(m, a4 + 0x92u, 0xFFFFu);
    wr32(m, a4 + 0xB8u, 0u);
    wr32(m, a4 + 0xB4u, 0u);
    wr32(m, a4 + 0xBCu, 0u);
    wr32(m, a4 + 0xC0u, 0u);
    wr16(m, a4 + 0xAEu, 0u);
    wr16(m, a4 + 0xD8u, 0u);
    wr16(m, a4 + 0x100u, 0u);
    wr16(m, a4 + 0x102u, 0u);
    wr16(m, a4 + 0x104u, 0u);
    wr16(m, a4 + 0x106u, 0u);
    wr16(m, a4 + 0xE0u, 0u);
    wr16(m, a4 + 0xE4u, 0u);
    wr16(m, a4 + 0xE8u, 0u);
    wr16(m, a4 + 0xECu, 0u);
    wr16(m, a4 + 0x278u, 0u);
    wr16(m, a4 + 0xE2u, 0u);
    wr16(m, a4 + 0xE6u, 0u);
    wr16(m, a4 + 0xEAu, 0u);
    wr16(m, a4 + 0xEEu, 0u);
    wr16(m, a4 + 0xF2u, 0u);
    wr16(m, a4 + 0x260u, 0u);
    wr16(m, a4 + 0x264u, 0u);
    wr16(m, a4 + 0x268u, 0u);
    wr16(m, a4 + 0x26Cu, 0u);
    wr16(m, a4 + 0x2FAu, 0u);
    wr16(m, a4 + 0x2FCu, 0u);
    wr32(m, a4 + 0x27Cu, 0u);
    wr16(m, a4 + 0x27Au, 0u);
    wr16(m, a4 + 0x10Cu, 0u);
    wr8(m, a4 + 0x262u, 0u);
    wr8(m, a4 + 0x266u, 0u);
    wr8(m, a4 + 0x2B0u, 0u);

    /* 0x055B4A..055BA0 */
    d0 = rd32(m, a4 + 8u);
    d2 = d0;
    d4 = d0;
    d6 = d0;
    d1 = rd32(m, a4 + 0x0Cu);
    d3 = d1;
    d5 = d1;
    d7 = d1;
    d0 += 0x3000u;
    wr32(m, a4 + 0x88u, d0);
    d2 -= 0x3000u;
    wr32(m, a4 + 0x84u, d2);
    d1 += 0x4000u;
    wr32(m, a4 + 0x8Cu, d1);
    d7 += 0x1200u;
    wr32(m, a4 + 0xA8u, d7);
    d4 += 0x1B00u;
    wr32(m, a4 + 0xA0u, d4);
    d6 -= 0x1B00u;
    wr32(m, a4 + 0x9Cu, d6);
    d5 -= 0x0900u;
    wr32(m, a4 + 0xA4u, d5);

    /* 0x055BA4..055C1C */
    wr32(m, a4 + 4u, 0x00055C22u);
    wr32(m, a4 + 0x0Cu, 0x00012C00u);
    wr32(m, a4 + 8u, 0u);
    wr16(m, a4 + 0xDEu, 0x00F0u);
    wr8(m, a4 + 0x105u, 0xFFu);
    wr8(m, a4 + 0x101u, 0xFFu);
    wr16(m, a4 + 0xD4u, 0x00A0u);
    wr16(m, a4 + 0xD6u, 0x0090u);
    wr32(m, a4 + 0x18u, 0u);
    wr32(m, a4 + 0x1Cu, 0u);
    wr32(m, a4 + 0x20u, 0u);
    wr32(m, a4 + 0x276u, 0x0000009Eu);
    wr32(m, a4 + 8u, 0u);
    wr32(m, a4 + 0x0Cu, 0xFFFFEE80u);
    wr8(m, a4 + 0x118u, 0xFFu);
    wr8(m, a4 + 0xAEu, 0xFFu);
    wr16(m, a4 + 0xB0u, 0u);
    wr16(m, a4 + 0xB2u, 0x0400u);
    wr16(m, a4 + 0x2F2u, 3u);
    wr16(m, a4 + 0x2F0u, 0x189Cu);
    wr16(m, a4 + 0xDEu, 0x003Fu);
    wr16(m, a4 + 0x2BAu, 0x0066u);

    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    r->d[4] = d4; r->d[5] = d5; r->d[6] = d6; r->d[7] = d7;

    /* 0x055C22 subq.w #$1, $de(a4) ; bpl.w $55cc6 */
    w = (uint16_t)(rd16(m, a4 + 0xDEu) - 1u);
    wr16(m, a4 + 0xDEu, w);
    if ((int16_t)w < 0) {
        return -1; /* 0x055C2A..0x055C86 (no capture reaches it yet, not counted) */
    }

    /* 0x055CC6..055CF2 */
    r->d[2] = set_word(r->d[2], 4u);
    r->a[0] = 0x00055C8Au;
    r->d[0] = set_word(r->d[0], 0x5684u);
    r->d[1] = set_word(r->d[1], 0x0Eu);
    push_long(m, r, 0x00055CDCu);
    if (Gl_002CCA(m, r) < 0)
        return -1;

    r->d[2] = set_word(r->d[2], 4u);
    r->a[0] = 0x00055CA8u;
    r->d[0] = set_word(r->d[0], 0x56C4u);
    r->d[1] = set_word(r->d[1], 0x0Eu);
    push_long(m, r, 0x00055CF2u);
    if (Gl_002CCA(m, r) < 0)
        return -1;

    r->d[2] = 4u;
    r->a[0] = 0x00055666u;
    r->d[0] = set_word(r->d[0], 0x5984u);
    r->d[1] = 0x0Eu;
    push_long(m, r, 0x00055D04u);
    if (Gl_002CCA(m, r) < 0)
        return -1;

    /* 0x055D04 jmp $5720c(pc) */
    return sub_05720C(m, r);
}
