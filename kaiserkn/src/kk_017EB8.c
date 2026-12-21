/* ROM 0x017EB8: set move id D7=0x5B and fall into 0x017ED4 (init anim 0x60, play SFX 0x59/0xAD, clear velocities, step anim via 0x0066DE until yield at 0x006906). */
#include "kk_auto.h"

/* 0x03C558: record active hitbox entry into A5+0x40F8 list. */
static void sKk_03C558(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a2 = r->a[2], a5 = r->a[5];
    uint32_t d0 = (r->d[0] & 0xFFFF0000u) | 1u;                              /* 0x03C558 move.w #$1, d0 */
    uint32_t d1, a1;
    uint16_t d2, d3;

    if (rd8(m, a2 + 1u) & 0x40u)                   /* 0x03C55C btst.b #$6, $1(a2) */
        d0 = (d0 & 0xFFFF0000u) | 2u;                                   /* 0x03C564 move.w #$2, d0 */
    r->d[0] = d0;
    d1 = rd32(m, a0 + 8u);                         /* 0x03C568 move.l $8(a0), d1 */
    r->d[1] = d1;
    if (d1 == 0u) {                                /* 0x03C56C beq.b $3c5ca */
        r->a[7] += 4u;                             /* 0x03C5CA rts */
        return;
    }
    push_word(m, r, (uint16_t)r->d[3]);            /* 0x03C56E move.w d3, -(a7) */
    push_word(m, r, (uint16_t)r->d[2]);            /* 0x03C570 move.w d2, -(a7) */
    d2 = rd16(m, a2 + 4u);                         /* 0x03C572 move.w $4(a2), d2 */
    d3 = rd16(m, a2 + 8u);                         /* 0x03C576 move.w $8(a2), d3 */
    a0 = d1;                                       /* 0x03C57A movea.l d1, a0 */
    a1 = rd32(m, a5 + 0x40F8u);                    /* 0x03C57C movea.l $40f8(a5), a1 */
    wr16(m, a1 + 0u, (uint16_t)d0);                /* 0x03C580 move.w d0, (a1) */
    wr32(m, a1 + 2u, a2);                          /* 0x03C582 move.l a2, $2(a1) */
    a1 += 6u;                                      /* 0x03C586 lea.l $6(a1), a1 */
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a0);         /* 0x03C58A move.w (a0)+, d1 */
    a0 += 2u;
    wr16(m, a1, (uint16_t)d1);                     /* 0x03C58C move.w d1, (a1)+ */
    a1 += 2u;
    if (rd8(m, a2 + 0x0Cu) & 1u) {                 /* 0x03C58E btst.b #$0, $c(a2) */
        for (;;) {
            wr32(m, a1, rd32(m, a0)); a0 += 4u; a1 += 4u;
            wr16(m, a1 - 4u, (uint16_t)(rd16(m, a1 - 4u) + d2));
            wr32(m, a1, rd32(m, a0)); a0 += 4u; a1 += 4u;
            wr16(m, a1 - 4u, (uint16_t)(rd16(m, a1 - 4u) + d3));
            d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - 1u);
            if ((uint16_t)d1 == 0xFFFFu)
                break;
        }
    } else {
        for (;;) {
            uint16_t w = (uint16_t)(-(int16_t)rd16(m, a0));
            a0 += 2u;
            w = (uint16_t)(w - rd16(m, a0));
            w = (uint16_t)(w + d2);
            d0 = (d0 & 0xFFFF0000u) | w;
            d0 = (d0 << 16) | (d0 >> 16);
            d0 = (d0 & 0xFFFF0000u) | rd16(m, a0);
            a0 += 2u;
            wr32(m, a1, d0); a1 += 4u;
            wr32(m, a1, rd32(m, a0)); a0 += 4u; a1 += 4u;
            wr16(m, a1 - 4u, (uint16_t)(rd16(m, a1 - 4u) + d3));
            d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - 1u);
            if ((uint16_t)d1 == 0xFFFFu)
                break;
        }
    }
    wr32(m, a5 + 0x40F8u, a1);                     /* 0x03C5C0 move.l a1, $40f8(a5) */
    wr8(m, a1, 0xFFu);                             /* 0x03C5C4 st.b (a1) */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, r->a[7] + 0u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, r->a[7] + 2u);
    r->a[7] += 8u;
}

/* 0x03C5DE (no capture reaches it yet, not counted): record active attackbox entry into A5+0x42FC list. */
static void sKk_03C5DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a2 = r->a[2], a5 = r->a[5];
    uint16_t d0 = 2u;                              /* 0x03C5DE move.w #$2, d0 */
    uint32_t d1, a1, saved_a1;

    if (rd8(m, a2 + 1u) & 0x40u)
        d0 = 1u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    d1 = (r->d[1] & 0xFFFF0000u) | rd16(m, a2 + 0x54u);
    d0 ^= (uint16_t)d1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = d1;
    if (d0 == 0u) {
        r->a[7] += 4u;
        return;
    }
    d1 = rd32(m, a0 + 0x0Cu);
    r->d[1] = d1;
    if (d1 == 0u) {
        r->a[7] += 4u;
        return;
    }
    d1 = 0u;
    a1 = rd32(m, a5 + 0x42FCu);
    push_long(m, r, a1);
    saved_a1 = a1;
    if (rd8(m, a0 + 0x12u) & 0x40u) {
        uint32_t a3;
        push_long(m, r, r->a[3]);
        a3 = a5 + 0x42F4u;
        d1 = 0xFFFFFFFFu;
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(0xFFFFu - rd16(m, a2 + 0x62u));
        for (;;) {
            a3 += 0x0Cu;
            if (a1 == a3)
                break;
            if ((uint16_t)d1 <= rd16(m, a3 + 2u))
                continue;
            while (a1 != a3) {
                a1 -= 4u; wr32(m, a1 + 12u, rd32(m, a1));
                a1 -= 4u; wr32(m, a1 + 12u, rd32(m, a1));
                a1 -= 4u; wr32(m, a1 + 12u, rd32(m, a1));
            }
            break;
        }
        r->a[3] = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }
    wr16(m, a1 + 0u, d0);
    wr16(m, a1 + 2u, (uint16_t)d1);
    wr32(m, a1 + 4u, a2);
    wr32(m, a1 + 8u, a0);
    a1 = saved_a1 + 0x0Cu;
    r->a[7] += 4u;
    wr32(m, a5 + 0x42FCu, a1);
    wr8(m, a1, 0xFFu);
    r->d[1] = d1;
    r->a[1] = a1;
    r->a[7] += 4u;
}

/* 0x0066DE: advance fighter animation script (A4) through yield at 0x006906. */
static int sKk_0066DE_to_yield(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a4 = r->a[4], a5 = r->a[5], a3;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint16_t w;

    d0 = (d0 & 0xFFFF0000u) | rd16(m, a2 + 0x62u); /* 0x0066DE move.w $62(a2), d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 1u); /* 0x0066E2 addq.w #$1, d0 */
L_66E4:
    wr16(m, a2 + 0x62u, (uint16_t)d0);             /* 0x0066E4 move.w d0, $62(a2) */
L_66E8:
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a4);         /* 0x0066E8 move.w (a4), d1 */
    if ((int16_t)(uint16_t)d1 < 0) {               /* 0x0066EA bpl.b $6742 */
        uint16_t nd1 = (uint16_t)(-(int16_t)(uint16_t)d1);
        d1 = (d1 & 0xFFFF0000u) | nd1;
        if (nd1 == 2u) {
            d0 = 0u;
            a4 = rd32(m, a4 + 2u);
            if (rd8(m, a4 + 0x10u) & 4u)
                wr16(m, a2 + 0x54u, 0u);
            goto L_66E4;
        }
        if ((int16_t)nd1 > 2) {
            d0 = (d0 & 0xFFFF0000u) | 0x01F4u;
            d2 = rd32(m, a4 - 4u);
            if (d2 != 0u)
                a4 -= 0x1Au;
            else
                a4 -= 0x10u;
            if (rd8(m, a4 + 0x10u) & 4u)
                wr16(m, a2 + 0x54u, 0u);
            goto L_66E4;
        }
        wr16(m, a2 + 0x5Eu, 0xFFFFu);
        goto L_69D0;
    }

    if ((int16_t)(uint16_t)d0 > (int16_t)(uint16_t)d1) {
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

    wr8(m, a2 + 0u, rd8(m, a4 + 7u));
    if (rd16(m, a2 + 0x64u) == 0u) {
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
            r->d[0] = d0; r->d[1] = 0x00120000u; r->d[2] = d2;
            r->a[4] = a4;
            push_long(m, r, 0x000067C2u);
            if (Kk_007A12(m, r) < 0)
                return -1;
            d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2];
            if (d2 != 0u) {
                wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d2);
                if ((rd8(m, a2 + 1u) & 0x10u) == 0u) {
                    uint32_t opp = rd32(m, a2 + 0x6Cu);
                    uint8_t fl = (rd8(m, opp + 1u) | rd8(m, a2 + 1u)) & 3u;
                    d0 = (d0 & 0xFFFF0000u) | fl;
                    w = (uint16_t)(fl - 3u);
                    d0 = (d0 & 0xFFFF0000u) | w;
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
    d0 = (d0 & 0xFFFF0000u) | w;
    wr16(m, a2 + 0x18u, w);

    push_long(m, r, r->d[7]);
    a3 = rd32(m, a2 + 0xAAu);
    r->d[7] = 3u;
    if (rd16(m, rd32(m, a2 + 0x6Cu) + 0x1Au) == 0u ||
        (rd8(m, a5 + 0x13A9u) & 1u) == 0u) {
        for (;;) {
            w = rd16(m, a3);
            d0 = (d0 & 0xFFFF0000u) | w;
            if (w != 0u) {
                r->d[0] = d0;
                r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, a3 + 2u) + rd16(m, a2 + 4u));
                r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, a3 + 4u) + rd16(m, a2 + 8u));
                r->d[4] = rd16(m, a3 + 6u);
                r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a3 + 8u);
                r->a[3] = a3;
                push_long(m, r, 0x00006874u);
                if (Kk_003E34(m, r) < 0)
                    return -1;
                d0 = r->d[0];
            }
            a3 += 0x0Au;
            w = (uint16_t)((uint16_t)r->d[7] - 1u);
            r->d[7] = (r->d[7] & 0xFFFF0000u) | w;
            if (w == 0xFFFFu)
                break;
        }
    }
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;

    r->d[0] = (d0 & 0xFFFF0000u) | rd16(m, a2 + 0x18u);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, a2 + 4u) + (uint16_t)r->d[6]);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a2 + 8u);
    r->d[4] = rd16(m, a2 + 0x10u);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | ((rd16(m, a2 + 0x12u) | rd16(m, a2 + 0x0Cu)) ^ rd16(m, a4 + 4u));
    r->d[1] = (d1 & 0xFFFF0000u) | rd16(m, a4 + 4u);
    r->a[3] = a3;
    push_long(m, r, 0x000068A8u);
    if (Kk_003E34(m, r) < 0)
        return -1;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a2 + 0x56u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a2 + 0x0Cu);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a2 + 4u);
    push_long(m, r, 0x000068B8u);
    if (Kk_0075CC(m, r) < 0)
        return -1;

    if (rd8(m, a5 + 0x3C24u) == 0u && (rd8(m, a2 + 2u) & 4u) != 0u) {
        uint32_t opp = rd32(m, a2 + 0x6Cu);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, opp + 0x56u);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, opp + 0x0Cu);
        r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a2 + 0xAEu);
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
    wr8(m, a5 + 0x3C24u, 0xFFu);                   /* 0x0068FE st.b $3c24(a5) */
    push_word(m, r, 1u);                           /* 0x006902 move.w #$1, -(a7) */
    r->pc = 0x00006906u;                           /* 0x006906 jsr $a86.w */
    return 1;

L_69D0:
    a3 = rd32(m, a2 + 0xAAu);
    if ((int8_t)rd8(m, a5 - 0x1E92u) == 0)
        wr16(m, a3, 0u);
    wr16(m, a3 + 0x0Au, 0u);
    wr16(m, a3 + 0x14u, 0u);
    wr16(m, a3 + 0x1Eu, 0u);
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[3] = a3;
    r->a[4] = a4;
    r->a[7] += 4u;
    return 0;
}

int Kk_017EB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x00017EB8u: break;
    case 0x00017F38u: goto L_017F2E;
    default: return -1;
    }

    r->d[7] = set_word(r->d[7], 0x005Bu);          /* 0x017EB8 move.w #$5b, d7 */
    /* 0x017EBC bra.b $17ed4 */
    wr16(m, a2 + 0x5Au, 0x0060u);                  /* 0x017ED4 move.w #$60, $5a(a2) */
    push_long(m, r, 0x00017EDEu);                  /* 0x017EDA jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0)
        return -1;
    push_long(m, r, r->d[0]);                      /* 0x017EDE movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x0059u);          /* 0x017EE2 move.w #$59, d0 */
    push_long(m, r, 0x00017EECu);                  /* 0x017EE6 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                    /* 0x017EEC movem.l (a7)+, d0 */
    r->a[7] += 4u;
    push_long(m, r, r->d[0]);                      /* 0x017EF0 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x00ADu);          /* 0x017EF4 move.w #$ad, d0 */
    push_long(m, r, 0x00017EFEu);                  /* 0x017EF8 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                    /* 0x017EFE movem.l (a7)+, d0 */
    r->a[7] += 4u;
    wr32(m, a2 + 0x34u, 0u);                       /* 0x017F02 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                       /* 0x017F06 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                       /* 0x017F0A clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                       /* 0x017F0E clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0005u);                  /* 0x017F12 move.w #$5, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                       /* 0x017F18 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                       /* 0x017F1C clr.w $9a(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                  /* 0x017F20 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                       /* 0x017F26 clr.w $54(a2) */
    push_long(m, r, 0x00017F2Eu);                  /* 0x017F2A jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0)
        return -1;

L_017F2E:
    while (rd16(m, a2 + 0x5Eu) == 0u) {            /* 0x017F2E tst.w $5e(a2) ; bne.b $17f3a */
        int rc;
        push_long(m, r, 0x00017F38u);              /* 0x017F34 jsr $66de.w */
        rc = sKk_0066DE_to_yield(m, r);
        if (rc == 1)
            return 0;
        if (rc < 0)
            return -1;
    }

    r->pc = 0x00017F3Au;                           /* 0x017F32 bne.b $17f3a */
    return 0;
}
