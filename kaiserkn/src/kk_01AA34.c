/* ROM 0x01AA34: airborne/ground throw check and attack launcher; handles grounded path at 0x01A71E (exiting via 0x005B72 -> 0x005BE8) and airborne path (calling Kk_007B0C/Kk_01AE8A or setting anim 0x3A/0x44 and entering 0x005CB4 -> 0x005CD6 -> 0x0066DE yielding at 0x000A86). */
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

/* 0x0066DE: advance fighter animation script (A4) through yield at 0x000A86. */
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
    push_long(m, r, 0x0000690Au);                  /* 0x006906 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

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

/* ROM 0x007A58 (no capture reaches it yet, not counted): check throw eligibility. */
static int sKk_007A58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = rd32(m, a2 + 0x6Cu);                            /* 0x007A58 movea.l $6c(a2),a3 */
    r->a[3] = a3;
    if ((rd8(m, a3) & 0x80u) != 0u) {                              /* 0x007A5C..0x007A62 */
        r->d[0] = 0xFFFFFFFFu;
        r->a[7] += 4u;
        return 0;
    }
    if ((rd8(m, a3) & 0x10u) != 0u && rd16(m, a3 + 0x1Au) != 0u) { /* 0x007A64..0x007A70 */
        r->d[0] = 0xFFFFFFFFu;
        r->a[7] += 4u;
        return 0;
    }
    if ((uint16_t)r->d[1] != 3u && (rd8(m, a3 + 1u) & 0x04u) != 0u) { /* 0x007A72..0x007A7E */
        r->d[0] = 0xFFFFFFFFu;
        r->a[7] += 4u;
        return 0;
    }
    if ((rd8(m, a3) & 0x04u) != 0u || rd16(m, a3 + 0xA6u) != 0u) { /* 0x007A80..0x007A8C */
        r->d[0] = 0xFFFFFFFFu;
        r->a[7] += 4u;
        return 0;
    }
    return -1;
}

/* ROM 0x005B7C: initialize fighter attack/move state A2 with D7.w AI-check limit and loop until cancelled/done, exiting via jmp ($78(A2)). */
static int sKk_005B7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w;

    push_long(m, r, 0x00005B80u);                                  /* 0x005B7C jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x00005B84u);                                  /* 0x005B80 jsr $76f0(pc) */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    wr32(m, a2 + 0x34u, 0u);                                       /* 0x005B84 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x005B88 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x005B8C clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x005B90 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x005B94 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x005B98 move.w #$b,$10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x005B9E clr.w $54(a2) */

    for (;;) {
        d0w = rd16(m, a2 + 0x62u);                                 /* 0x005BA2 move.w $62(a2),d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d0w < (int16_t)(uint16_t)r->d[7]) {           /* 0x005BA6..0x005BA8 cmp.w d7,d0 ; bge.b $5bb6 */
            push_long(m, r, r->d[7]);                              /* 0x005BAA movem.l d7,-(a7) */
            push_long(m, r, 0x00005BB2u);                          /* 0x005BAE jsr $6a32(pc) */
            if (Kk_006A32(m, r) < 0) {
                return -1;
            }
            r->d[7] = rd32(m, r->a[7]);                            /* 0x005BB2 movem.l (a7)+,d7 */
            r->a[7] += 4u;
        }

        if ((rd8(m, a2 + 1u) & 0x20u) != 0u ||                     /* 0x005BB6..0x005BBC */
            rd16(m, a2 + 0x5Eu) != 0u) {                           /* 0x005BBE..0x005BC2 */
            wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));  /* 0x005BC4 bclr.b #$5,$1(a2) */
            wr16(m, a2 + 0x5Cu, 0u);                               /* 0x005BCA clr.w $5c(a2) */
            wr16(m, a2 + 0x5Eu, 0u);                               /* 0x005BCE clr.w $5e(a2) */
            wr16(m, a2 + 0x9Au, 0u);                               /* 0x005BD2 clr.w $9a(a2) */
            if ((rd8(m, a2) & 0x40u) != 0u) {                      /* 0x005BD6..0x005BDC */
                wr16(m, a2 + 0x9Au, 0x0032u);                      /* 0x005BDE move.w #$32,$9a(a2) */
            }
            r->a[0] = rd32(m, a2 + 0x78u);                         /* 0x005BE4 movea.l $78(a2),a0 */
            { r->pc = r->a[0]; return 0; }                                              /* 0x005BE8 jmp (a0) (stack untouched) */
        }

        /* 0x005BEA (no capture reaches it yet, not counted) */
        push_long(m, r, 0x00005BEEu);
        if (sKk_0066DE_to_yield(m, r) == 0) {
            return 0;
        }
        return -1;
    }
}

/* ROM 0x005CD6: airborne attack loop, yields via 0x0066DE -> 0x000A86. */
static int sKk_005CD6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    push_long(m, r, 0x00005CDAu);                                  /* 0x005CD6 jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x04u));          /* 0x005CDA bclr.b #$2,$3(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x005CE0 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x005CE4 move.w #$b,$10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x005CEA clr.w $54(a2) */
    push_long(m, r, 0x00005D0Au);                                  /* 0x005CEE..0x005D06 jsr $66de(pc) */
    return sKk_0066DE_to_yield(m, r);
}

int Kk_01AA34(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint8_t b;

    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x01AA34..0x01AA36 tst.b (a2) ; bpl.w $1a71e */
        push_long(m, r, 0x0001A722u);                              /* 0x01A71E jsr $7722.w */
        if (Kk_007722(m, r) < 0) {
            return -1;
        }
        if ((int16_t)(uint16_t)r->d[0] <= 0x003E) {                /* 0x01A722..0x01A726 cmpi.w #$3e,d0 ; bgt.b $1a736 */
            /* 0x01A728..0x01A732 (no capture reaches it yet, not counted) */
            r->d[0] = 0x1Au;
            r->d[1] = 0u;
            push_long(m, r, 0x0001A730u);
            if (sKk_007A58(m, r) < 0) {
                return -1;
            }
            if ((int16_t)(uint16_t)r->d[0] >= 0) {
                return Kk_01AE8A(m, r);
            }
        }
        push_long(m, r, r->d[0]);                                  /* 0x01A736 movem.l d0,-(a7) */
        r->d[0] = set_word(r->d[0], 0x00B1u);                      /* 0x01A73A move.w #$b1,d0 */
        push_long(m, r, 0x0001A744u);                              /* 0x01A73E jsr $7c16.l */
        if (Kk_007C16(m, r) < 0) {
            return -1;
        }
        r->d[0] = rd32(m, r->a[7]);                                /* 0x01A744 movem.l (a7)+,d0 */
        r->a[7] += 4u;

        push_long(m, r, 0x0001A74Cu);                              /* 0x01A748 jsr $76f0.w */
        if (Kk_0076F0(m, r) < 0) {
            return -1;
        }
        push_long(m, r, 0x0001A750u);                              /* 0x01A74C jsr $7722.w */
        if (Kk_007722(m, r) < 0) {
            return -1;
        }
        if ((int16_t)(uint16_t)r->d[0] > 0x003C) {                 /* 0x01A750..0x01A754 cmpi.w #$3c,d0 ; ble.b $1a760 */
            wr16(m, a2 + 0x5Au, 0x0026u);                          /* 0x01A756 move.w #$26,$5a(a2) */
        } else {
            wr16(m, a2 + 0x5Au, 0x001Cu);                          /* 0x01A760 move.w #$1c,$5a(a2) */
        }
        r->d[7] = 4u;                                              /* 0x01A75C/0x01A766 jmp $5b72.w */
        return sKk_005B7C(m, r);
    }

    b = (uint8_t)~rd8(m, a2 + 0x67u);                              /* 0x01AA3A..0x01AA3E move.b $67(a2),d0 ; not.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b != 0u) {                                                 /* 0x01AA40 beq.b $1aa7c */
        b &= 0x0Fu;                                                /* 0x01AA42 andi.b #$f,d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        if (b != 1u) {                                             /* 0x01AA46..0x01AA4A cmpi.b #$1,d0 ; beq.b $1aa7c */
            push_long(m, r, 0x0001AA50u);                              /* 0x01AA4C jsr $7722.w */
            if (Kk_007722(m, r) < 0) {
                return -1;
            }
            if ((int16_t)(uint16_t)r->d[0] <= 0x0044) {                /* 0x01AA50..0x01AA54 cmpi.w #$44,d0 ; bgt.b $1aa7c */
                int16_t dy = (int16_t)(rd16(m, rd32(m, a2 + 0x6Cu) + 8u) - rd16(m, a2 + 8u)); /* 0x01AA56..0x01AA5E move.w ([$6c,a2],$8),d0 ; sub.w $8(a2),d0 */
                r->d[0] = set_word(r->d[0], (uint16_t)dy);
                if (dy >= -0x20 && dy <= 0x20) {                       /* 0x01AA62..0x01AA6C cmpi.w #$ffe0,d0 ; blt ; cmpi.w #$20,d0 ; bgt */
                    r->d[0] = 0x1Au;
                    r->d[1] = 2u;                                      /* 0x01AA6E..0x01AA70 moveq #$1a,d0 ; moveq #$2,d1 */
                    push_long(m, r, 0x0001AA76u);                      /* 0x01AA72 jsr $7b0c.w */
                    if (Kk_007B0C(m, r) < 0) {
                        return -1;
                    }
                    if ((int16_t)(uint16_t)r->d[0] >= 0) {         /* 0x01AA76..0x01AA78 tst.w d0 ; bpl.w $1ae8a */
                        r->pc = 0x0001AE8Au;                       /* throw body: Kk_01AE8A */
                        return 0;
                    }
                }
            }
        }
    }

    push_long(m, r, r->d[0]);                                      /* 0x01AA7C movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00B1u);                          /* 0x01AA80 move.w #$b1,d0 */
    push_long(m, r, 0x0001AA8Au);                                  /* 0x01AA84 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01AA8A movem.l (a7)+,d0 */
    r->a[7] += 4u;

    if (rd32(m, a2 + 0x34u) == 0u) {                               /* 0x01AA8E..0x01AA92 tst.l $34(a2) ; bne.b $1aa9e */
        wr16(m, a2 + 0x5Au, 0x003Au);                                  /* 0x01AA94..0x01AA9A move.w #$3a,$5a(a2) ; jmp $5cb4.w */
    } else {
        wr16(m, a2 + 0x5Au, 0x0044u);                                  /* 0x01AA9E..0x01AAA4 move.w #$44,$5a(a2) ; jmp $5cb4.w */
    }
    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x005CB4..0x005CBA btst.b #$7,$0(a2) ; beq.w $5b72 */
        r->d[7] = 4u;
        return sKk_005B7C(m, r);
    }
    return sKk_005CD6(m, r);                                       /* 0x005CBE bra.b $5cd6 */
}
