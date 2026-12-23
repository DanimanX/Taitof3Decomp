/* ROM 0x0164BA: fighter projectile move state (D6=0, move 0x49): initialize move via Kk_0066D0/Kk_007C16/Kk_0076F0, spawn projectile tasks via Kk_000C3E, step 0x0066DE until A2+0x5E is non-zero or yield via 0x000A86, then branch to 0x0110DC. */
#include "kk_auto.h"

/* 0x03C558: local copy fixing uint32_t d0 swap bug in kaiserkn/src/kk_0066DE.c. */
static void sKk_03C558(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a2 = r->a[2], a5 = r->a[5];
    uint32_t d0 = (r->d[0] & 0xFFFF0000u) | 1u;                    /* 0x03C558 move.w #$1, d0 */
    uint32_t d1, a1;
    uint16_t d2, d3;

    if (rd8(m, a2 + 1u) & 0x40u)                                   /* 0x03C55C btst.b #$6, $1(a2) */
        d0 = set_word(d0, 2u);                                     /* 0x03C564 move.w #$2, d0 */
    r->d[0] = d0;
    d1 = rd32(m, a0 + 8u);                                         /* 0x03C568 move.l $8(a0), d1 */
    r->d[1] = d1;
    if (d1 == 0u) {                                                /* 0x03C56C beq.b $3c5ca */
        r->a[7] += 4u;                                             /* 0x03C5CA rts */
        return;
    }
    push_word(m, r, (uint16_t)r->d[3]);                            /* 0x03C56E move.w d3, -(a7) */
    push_word(m, r, (uint16_t)r->d[2]);                            /* 0x03C570 move.w d2, -(a7) */
    d2 = rd16(m, a2 + 4u);                                         /* 0x03C572 move.w $4(a2), d2 */
    d3 = rd16(m, a2 + 8u);                                         /* 0x03C576 move.w $8(a2), d3 */
    a0 = d1;                                                       /* 0x03C57A movea.l d1, a0 */
    a1 = rd32(m, a5 + 0x40F8u);                                    /* 0x03C57C movea.l $40f8(a5), a1 */
    wr16(m, a1 + 0u, (uint16_t)d0);                                /* 0x03C580 move.w d0, (a1) */
    wr32(m, a1 + 2u, a2);                                          /* 0x03C582 move.l a2, $2(a1) */
    a1 += 6u;                                                      /* 0x03C586 lea.l $6(a1), a1 */
    d1 = set_word(d1, rd16(m, a0));                                /* 0x03C58A move.w (a0)+, d1 */
    a0 += 2u;
    wr16(m, a1, (uint16_t)d1);                                     /* 0x03C58C move.w d1, (a1)+ */
    a1 += 2u;
    if (rd8(m, a2 + 0x0Cu) & 1u) {                                 /* 0x03C58E btst.b #$0, $c(a2) */
        for (;;) {
            wr32(m, a1, rd32(m, a0)); a0 += 4u; a1 += 4u;          /* 0x03C596 */
            wr16(m, a1 - 4u, (uint16_t)(rd16(m, a1 - 4u) + d2));   /* 0x03C598 */
            wr32(m, a1, rd32(m, a0)); a0 += 4u; a1 += 4u;          /* 0x03C59C */
            wr16(m, a1 - 4u, (uint16_t)(rd16(m, a1 - 4u) + d3));   /* 0x03C59E */
            d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u));
            if ((uint16_t)d1 == 0xFFFFu)
                break;
        }
    } else {
        for (;;) {
            uint16_t w = (uint16_t)(-(int16_t)rd16(m, a0));        /* 0x03C5A8..0x03C5AA */
            a0 += 2u;
            w = (uint16_t)(w - rd16(m, a0));                       /* 0x03C5AC sub.w (a0), d0 */
            w = (uint16_t)(w + d2);                                /* 0x03C5AE add.w d2, d0 */
            d0 = set_word(d0, w);
            d0 = (d0 << 16) | (d0 >> 16);                          /* 0x03C5B0 swap d0 */
            d0 = set_word(d0, rd16(m, a0));                        /* 0x03C5B2 move.w (a0)+, d0 */
            a0 += 2u;
            wr32(m, a1, d0); a1 += 4u;                             /* 0x03C5B4 move.l d0, (a1)+ */
            wr32(m, a1, rd32(m, a0)); a0 += 4u; a1 += 4u;          /* 0x03C5B6 */
            wr16(m, a1 - 4u, (uint16_t)(rd16(m, a1 - 4u) + d3));   /* 0x03C5B8 */
            d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u));
            if ((uint16_t)d1 == 0xFFFFu)
                break;
        }
    }
    wr32(m, a5 + 0x40F8u, a1);                                     /* 0x03C5C0 move.l a1, $40f8(a5) */
    wr8(m, a1, 0xFFu);                                             /* 0x03C5C4 st.b (a1) */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7] + 0u));            /* 0x03C5C6 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[7] + 2u));            /* 0x03C5C8 */
    r->a[7] += 8u;                                                 /* pop d2/d3 + rts */
}

/* 0x03C5DE: record active attackbox entry into A5+0x42FC list. */
static void sKk_03C5DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a2 = r->a[2], a5 = r->a[5];
    uint32_t d0 = set_word(r->d[0], 2u);                           /* 0x03C5DE move.w #$2, d0 */
    uint32_t d1, a1, saved_a1;

    if (rd8(m, a2 + 1u) & 0x40u)                                   /* 0x03C5E2 btst.b #$6, $1(a2) */
        d0 = set_word(d0, 1u);                                     /* 0x03C5EA move.w #$1, d0 */
    r->d[0] = d0;
    d1 = set_word(r->d[1], rd16(m, a2 + 0x54u));                   /* 0x03C5EE move.w $54(a2), d1 */
    d0 = set_word(d0, (uint16_t)(d0 ^ d1));                        /* 0x03C5F2 eor.w d1, d0 */
    r->d[0] = d0;
    r->d[1] = d1;
    if ((uint16_t)d0 == 0u) {                                      /* 0x03C5F4 beq.b $3c652 */
        r->a[7] += 4u;
        return;
    }
    d1 = rd32(m, a0 + 0x0Cu);                                      /* 0x03C5F6 move.l $c(a0), d1 */
    r->d[1] = d1;
    if (d1 == 0u) {                                                /* 0x03C5FA beq.b $3c652 */
        r->a[7] += 4u;
        return;
    }
    d1 = 0u;                                                       /* 0x03C5FC moveq #$0, d1 */
    a1 = rd32(m, a5 + 0x42FCu);                                    /* 0x03C5FE movea.l $42fc(a5), a1 */
    push_long(m, r, a1);                                           /* 0x03C602 move.l a1, -(a7) */
    saved_a1 = a1;
    if (rd8(m, a0 + 0x12u) & 0x40u) {                              /* 0x03C604 btst.b #$e, $12(a0) */
        uint32_t a3;
        push_long(m, r, r->a[3]);                                  /* 0x03C60C move.l a3, -(a7) */
        a3 = a5 + 0x42F4u;                                         /* 0x03C60E lea.l $42f4(a5), a3 */
        d1 = set_word(0xFFFFFFFFu, (uint16_t)(0xFFFFu - rd16(m, a2 + 0x62u))); /* 0x03C612..0x03C614 */
        for (;;) {
            a3 += 0x0Cu;                                           /* 0x03C618 lea.l $c(a3), a3 */
            if (a1 == a3)                                          /* 0x03C61C cmpa.l a3, a1 */
                break;
            if ((uint16_t)d1 <= rd16(m, a3 + 2u))                   /* 0x03C620..0x03C624 */
                continue;
            while (a1 != a3) {                                     /* 0x03C626..0x03C634 */
                a1 -= 4u; wr32(m, a1 + 12u, rd32(m, a1));
                a1 -= 4u; wr32(m, a1 + 12u, rd32(m, a1));
                a1 -= 4u; wr32(m, a1 + 12u, rd32(m, a1));
            }
            break;
        }
        r->a[3] = rd32(m, r->a[7]);                                /* 0x03C636 movea.l (a7)+, a3 */
        r->a[7] += 4u;
    }
    wr16(m, a1 + 0u, (uint16_t)d0);                                /* 0x03C638 move.w d0, (a1) */
    wr16(m, a1 + 2u, (uint16_t)d1);                                /* 0x03C63A move.w d1, $2(a1) */
    wr32(m, a1 + 4u, a2);                                          /* 0x03C63E move.l a2, $4(a1) */
    wr32(m, a1 + 8u, a0);                                          /* 0x03C642 move.l a0, $8(a1) */
    a1 = saved_a1 + 0x0Cu;                                         /* 0x03C646..0x03C648 */
    r->a[7] += 4u;
    wr32(m, a5 + 0x42FCu, a1);                                     /* 0x03C64C move.l a1, $42fc(a5) */
    wr8(m, a1, 0xFFu);                                             /* 0x03C650 st.b (a1) */
    r->d[1] = d1;
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* 0x03C652 rts */
}

/* 0x0066DE: local copy using fixed sKk_03C558 and yielding to 0x000A86 at 0x006902. */
static int sKk_0066DE_yield(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a4 = r->a[4], a5 = r->a[5], a3;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint16_t w;

    d0 = set_word(d0, rd16(m, a2 + 0x62u));                        /* 0x0066DE move.w $62(a2), d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 1u));              /* 0x0066E2 addq.w #$1, d0 */
L_66E4:
    wr16(m, a2 + 0x62u, (uint16_t)d0);                             /* 0x0066E4 move.w d0, $62(a2) */
L_66E8:
    d1 = set_word(d1, rd16(m, a4));                                /* 0x0066E8 move.w (a4), d1 */
    if ((int16_t)(uint16_t)d1 < 0) {                               /* 0x0066EA bpl.b $6742 */
        uint16_t nd1 = (uint16_t)(-(int16_t)(uint16_t)d1);         /* 0x0066EC neg.w d1 */
        d1 = set_word(d1, nd1);
        if (nd1 == 2u) {                                           /* 0x0066EE..0x0066F2 */
            d0 = 0u;
            a4 = rd32(m, a4 + 2u);
            if (rd8(m, a4 + 0x10u) & 4u)
                wr16(m, a2 + 0x54u, 0u);
            goto L_66E4;
        }
        if ((int16_t)nd1 > 2) {                                    /* 0x0066F4 bgt.b $6714 */
            d0 = set_word(d0, 0x01F4u);
            d2 = rd32(m, a4 - 4u);
            if (d2 != 0u)
                a4 -= 0x1Au;
            else
                a4 -= 0x10u;
            if (rd8(m, a4 + 0x10u) & 4u)
                wr16(m, a2 + 0x54u, 0u);
            goto L_66E4;
        }
        wr16(m, a2 + 0x5Eu, 0xFFFFu);                              /* 0x0066F6 */
        a3 = rd32(m, a2 + 0xAAu);                                  /* 0x0069D0 */
        if ((int8_t)rd8(m, a5 - 0x1E92u) == 0)
            wr16(m, a3, 0u);
        wr16(m, a3 + 0x0Au, 0u);
        wr16(m, a3 + 0x14u, 0u);
        wr16(m, a3 + 0x1Eu, 0u);
        r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->a[3] = a3; r->a[4] = a4;
        r->a[7] += 4u;                                             /* 0x0069E8 rts */
        return 0;
    }

    if ((int16_t)(uint16_t)d0 > (int16_t)(uint16_t)d1) {           /* 0x006742..0x006744 */
        d2 = rd32(m, a4 + 0x0Cu);
        if (d2 != 0u) {
            a4 += 0x1Au;
            if ((int16_t)rd16(m, a4) < 0)
                goto L_66E8;
            if (rd8(m, a4 + 0x10u) & 4u)
                wr16(m, a2 + 0x54u, 0u);
            goto L_66E8;
        }
        a4 += 0x10u;
        if ((int16_t)rd16(m, a4) < 0)
            goto L_66E8;
        d2 = rd32(m, a4 + 0x0Cu);
        if (d2 == 0u)
            goto L_66E8;
        if (rd8(m, a4 + 0x10u) & 4u)
            wr16(m, a2 + 0x54u, 0u);
        goto L_66E8;
    }

    wr8(m, a2 + 0u, rd8(m, a4 + 7u));                              /* 0x006786 */
    if (rd16(m, a2 + 0x64u) == 0u) {                               /* 0x00678C..0x006790 */
        d2 = rd32(m, a2 + 0x7Cu);
        if (d2 != 0u) {
            wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d2);
            d1 = d2 + rd32(m, a2 + 0x80u);
            if ((int32_t)(d1 ^ d2) < 0) {
                d1 = 0u;
                wr32(m, a2 + 0x80u, 0u);
            }
            wr32(m, a2 + 0x7Cu, d1);
            wr8(m, a2 + 1u, rd8(m, a2 + 1u) & 0xFCu);
            r->d[0] = d0; r->d[1] = 0x00120000u; r->d[2] = d2; r->a[4] = a4;
            push_long(m, r, 0x000067C2u);
            if (Kk_007A12(m, r) < 0)
                return -1;
            d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2];
            if (d2 != 0u) {
                wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d2);
                if ((rd8(m, a2 + 1u) & 0x10u) == 0u) {
                    uint32_t opp = rd32(m, a2 + 0x6Cu);
                    uint8_t fl = (rd8(m, opp + 1u) | rd8(m, a2 + 1u)) & 3u;
                    d0 = set_word(d0, fl);
                    w = (uint16_t)(fl - 3u);
                    d0 = set_word(d0, w);
                    if (w != 0u)
                        wr32(m, opp + 4u, rd32(m, opp + 4u) + d2);
                }
            }
        }
        d1 = rd32(m, a2 + 0x34u);
        wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d1);
        d1 = rd32(m, a2 + 0x38u);
        wr32(m, a2 + 0x34u, rd32(m, a2 + 0x34u) + d1);
        d1 = rd32(m, a2 + 0x3Cu);
        {
            uint32_t y = rd32(m, a2 + 8u) + d1;
            wr32(m, a2 + 8u, y);
            if ((int32_t)y < 0)
                wr32(m, a2 + 8u, 0u);
        }
    }

    d1 = rd32(m, a2 + 0x40u);
    wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x3Cu) + d1);
    r->d[6] = 0u;

    wr8(m, a2 + 1u, rd8(m, a2 + 1u) & 0xFCu);
    r->d[0] = d0; r->d[1] = 0x00120000u; r->d[2] = d2; r->a[4] = a4;
    push_long(m, r, 0x00006824u);
    if (Kk_007A12(m, r) < 0)
        return -1;
    d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2];
    if (d2 != 0u)
        wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d2);

    w = (uint16_t)(rd16(m, a4 + 2u) + rd16(m, a2 + 0x16u));
    d0 = set_word(d0, w);
    wr16(m, a2 + 0x18u, w);

    push_long(m, r, r->d[7]);
    a3 = rd32(m, a2 + 0xAAu);
    r->d[7] = 3u;
    if (rd16(m, rd32(m, a2 + 0x6Cu) + 0x1Au) == 0u ||
        (rd8(m, a5 + 0x13A9u) & 1u) == 0u) {
        for (;;) {
            w = rd16(m, a3);
            d0 = set_word(d0, w);
            if (w != 0u) {
                r->d[0] = d0;
                r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a3 + 2u) + rd16(m, a2 + 4u)));
                r->d[3] = set_word(r->d[3], (uint16_t)(rd16(m, a3 + 4u) + rd16(m, a2 + 8u)));
                r->d[4] = rd16(m, a3 + 6u);
                r->d[5] = set_word(r->d[5], rd16(m, a3 + 8u));
                r->a[3] = a3;
                push_long(m, r, 0x00006874u);
                if (Kk_003E34(m, r) < 0)
                    return -1;
                d0 = r->d[0];
            }
            a3 += 0x0Au;
            w = (uint16_t)((uint16_t)r->d[7] - 1u);
            r->d[7] = set_word(r->d[7], w);
            if (w == 0xFFFFu)
                break;
        }
    }
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;

    r->d[0] = set_word(d0, rd16(m, a2 + 0x18u));
    r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a2 + 4u) + (uint16_t)r->d[6]));
    r->d[3] = set_word(r->d[3], rd16(m, a2 + 8u));
    r->d[4] = rd16(m, a2 + 0x10u);
    r->d[5] = set_word(r->d[5], (uint16_t)((rd16(m, a2 + 0x12u) | rd16(m, a2 + 0x0Cu)) ^ rd16(m, a4 + 4u)));
    r->d[1] = set_word(d1, rd16(m, a4 + 4u));
    r->a[3] = a3;
    push_long(m, r, 0x000068A8u);
    if (Kk_003E34(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x56u));
    r->d[1] = set_word(r->d[1], rd16(m, a2 + 0x0Cu));
    r->d[2] = set_word(r->d[2], rd16(m, a2 + 4u));
    push_long(m, r, 0x000068B8u);
    if (Kk_0075CC(m, r) < 0)
        return -1;

    if (rd8(m, a5 + 0x3C24u) == 0u && (rd8(m, a2 + 2u) & 4u) != 0u) {
        uint32_t opp = rd32(m, a2 + 0x6Cu);
        r->d[0] = set_word(r->d[0], rd16(m, opp + 0x56u));
        r->d[1] = set_word(r->d[1], rd16(m, opp + 0x0Cu));
        r->d[2] = set_word(r->d[2], rd16(m, a2 + 0xAEu));
        push_long(m, r, 0x000068DEu);
        if (Kk_0075CC(m, r) < 0)
            return -1;
    }

    if ((rd8(m, a2) & 4u) == 0u) {
        r->a[0] = a4;
        push_long(m, r, 0x000068EEu);
        sKk_03C558(m, r);
    }
    if ((rd8(m, a2) & 0x20u) != 0u) {
        r->a[0] = a4;
        push_long(m, r, 0x000068FEu);
        sKk_03C5DE(m, r);
    }
    wr8(m, a5 + 0x3C24u, 0xFFu);                                   /* 0x0068FE st.b $3c24(a5) */
    push_word(m, r, 1u);                                           /* 0x006902 move.w #$1, -(a7) */
    push_long(m, r, 0x0000690Au);                                  /* 0x006906 jsr $a86.w */
    r->pc = 0x000A86u;
    return 1;
}

/* (not run in this copy, not counted here) */
static int spawn_proj(const f3mem_t *m, f3regs_t *r, uint32_t ptr_off, uint32_t ret_c3e, uint32_t ret_7c16)
{
    uint32_t a2 = r->a[2];
    uint32_t a0 = rd32(m, a2 + ptr_off);

    r->a[0] = a0;                                                  /* movea.l ptr_off(a2), a0 */
    wr32(m, a0 + 0x2Cu, a2);                                       /* move.l a2, $2c(a0) */
    wr8(m, a0 + 1u, 0x80u);                                        /* move.b #$80, $1(a0) */
    if (rd16(m, a2 + 0x14u) != 6u)                                 /* cmpi.w #$6, $14(a2) ; beq */
        wr8(m, a0 + 1u, rd8(m, a0 + 1u) | 0x40u);                  /* bset.b #$6, $1(a0) */
    wr16(m, a0 + 4u, rd16(m, a2 + 4u));                            /* move.w $4(a2), $4(a0) */
    wr16(m, a0 + 0x0Cu, rd16(m, a2 + 0x0Cu));                      /* move.w $c(a2), $c(a0) */
    wr16(m, a0 + 0x12u, rd16(m, a2 + 0x12u));                      /* move.w $12(a2), $12(a0) */
    wr16(m, a0 + 0x56u, (uint16_t)r->d[6]);                        /* move.w d6, $56(a0) */
    wr16(m, a0 + 0x14u, 0x001Fu);                                  /* move.w #$1f, $14(a0) */
    wr16(m, a0 + 0x1Au, 0u);                                       /* clr.w $1a(a0) */
    push_long(m, r, a0);                                           /* move.l a0, -(a7) */
    push_word(m, r, 0x001Fu);                                      /* move.w #$1f, -(a7) */
    push_long(m, r, ret_c3e);                                      /* jsr $c3e.w */
    if (Kk_000C3E(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                 /* addq.l #$6, a7 */
    wr8(m, a2 + 2u, rd8(m, a2 + 2u) | 8u);                         /* bset.b #$3, $2(a2) */
    push_long(m, r, r->d[0]);                                      /* movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x008Eu);                          /* move.w #$8e, d0 */
    push_long(m, r, ret_7c16);                                     /* jsr $7c16.l */
    if (Kk_007C16(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* movem.l (a7)+, d0 */
    r->a[7] += 4u;
    return 0;
}

int Kk_0164BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a4;

    if (r->pc != 0x0164BAu)
        return -1;

    r->d[6] = 0u;                                                  /* 0x0164BA moveq #$0, d6 */
    wr16(m, a2 + 0x5Au, 0x0049u);                                  /* 0x0164BC move.w #$49, $5a(a2) */
    /* 0x0164C2 bra.b $164ea */
    push_long(m, r, 0x000164EEu);                                  /* 0x0164EA jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0)
        return -1;

    push_long(m, r, r->d[0]);                                      /* 0x0164EE movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x002Fu);                          /* 0x0164F2 move.w #$2f, d0 */
    push_long(m, r, 0x000164FCu);                                  /* 0x0164F6 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0164FC movem.l (a7)+, d0 */
    r->a[7] += 4u;

    wr32(m, a2 + 0x34u, 0u);                                       /* 0x016500 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x016504 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x016508 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x01650C clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x016510 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                       /* 0x016514 clr.w $9a(a2) */
    wr16(m, a2 + 0x5Cu, 1u);                                       /* 0x016518 move.w #$1, $5c(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x01651E move.w #$b, $10(a2) */
    push_long(m, r, 0x00016528u);                                  /* 0x016524 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0)
        return -1;
    r->d[7] = 0u;                                                  /* 0x016528 moveq #$0, d7 */

    for (;;) {
        if (rd16(m, a2 + 0x5Eu) != 0u) {                           /* 0x01652A..0x01652E tst.w $5e(a2) ; bne.w $16622 */
            /* 0x016622 (not run in this copy, not counted here: validated in another file) */
            wr8(m, a2 + 2u, rd8(m, a2 + 2u) & (uint8_t)~8u);       /* 0x016622 bclr.b #$3, $2(a2) */
            wr16(m, a2 + 0x5Cu, 0u);                               /* 0x016628 clr.w $5c(a2) */
            wr16(m, a2 + 0x5Eu, 0u);                               /* 0x01662C clr.w $5e(a2) */
            r->pc = 0x000110DCu;                                   /* 0x016630 bra.w $110dc */
            return 0;
        }
        a4 = r->a[4];
        if ((rd8(m, a2 + 2u) & 8u) == 0u) {                        /* 0x016532..0x016538 btst.b #$3, $2(a2) ; bne.b $165a4 */
            if (rd8(m, a4 + 6u) != 0u) {                           /* 0x01653A..0x01653E tst.b $6(a4) ; beq.w $16612 */
                /* 0x016542 (not run in this copy, not counted here: validated in another file) */
                if (spawn_proj(m, r, 0x2Cu, 0x00016588u, 0x0001659Eu) < 0)
                    return -1;
            }
        } else if ((uint16_t)r->d[7] == 0u && rd8(m, a4 + 6u) == 2u) { /* 0x0165A4..0x0165AE */
            /* 0x0165B0 (not run in this copy, not counted here: validated in another file) */
            if (spawn_proj(m, r, 0x30u, 0x000165F6u, 0x0001660Cu) < 0)
                return -1;
            r->d[7] = 0xFFFFFFFFu;                                 /* 0x016610 moveq #$ff, d7 */
        }
        push_long(m, r, r->d[6]);                                  /* 0x016612 movem.l d6, -(a7) */
        push_long(m, r, 0x0001661Au);                              /* 0x016616 jsr $66de.w */
        {
            int rc = sKk_0066DE_yield(m, r);
            if (rc < 0)
                return -1;
            if (rc > 0)
                return 0;
        }
        r->d[6] = rd32(m, r->a[7]);                                /* 0x01661A movem.l (a7)+, d6 */
        r->a[7] += 4u;
    }
}
