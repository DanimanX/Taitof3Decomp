/* ROM 0x0101EE: fighter throw/hold animation loop; updates held opponent offset via 0x0075F8, spawns effects via 0x000CC4 and SFX via 0x007C16, handles exit state at 0x01031E, and yields inside 0x0066DE at 0x000A86.
 * ROM 0x010200: Ghidra's separate entry for the displacement word of cmpi.b #$1,$6(a4) at 0x0101FC (mid-instruction, covered by this translation). */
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

int Kk_0101EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w;

    if (rd16(m, a2 + 0x5Eu) != 0u) {                               /* 0x0101EE..0x0101F2 tst.w $5e(a2) ; bne.w $1031e */
        wr16(m, a2 + 0x5Au, 0x005Cu);                              /* 0x01031E move.w #$5c,$5a(a2) */
        push_long(m, r, 0x00010328u);                              /* 0x010324 jsr $66d0.w */
        if (Kk_0066D0(m, r) < 0) {
            return -1;
        }
        wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x01u));      /* 0x010328 bclr.b #$0,$3(a2) */
        wr16(m, a2 + 8u, 0x005Cu);                                 /* 0x01032E move.w #$5c,$8(a2) */
        wr32(m, a2 + 0x34u, 0x00010000u);                          /* 0x010334 move.l #$10000,$34(a2) */
        wr32(m, a2 + 0x3Cu, 0x00020000u);                          /* 0x01033C move.l #$20000,$3c(a2) */
        wr32(m, a2 + 0x40u, 0xFFFFC000u);                          /* 0x010344 move.l #$ffffc000,$40(a2) */
        wr16(m, a2 + 0x5Eu, 0u);                                   /* 0x01034C clr.w $5e(a2) */
        wr16(m, a2 + 0x62u, 0u);                                   /* 0x010350 clr.w $62(a2) */
        r->d[7] = 0u;                                              /* 0x010354 moveq #$0,d7 */
        r->a[0] = rd32(m, a2 + 0xAAu);                             /* 0x010356 movea.l $aa(a2),a0 */
        wr16(m, r->a[0], 0u);                                      /* 0x01035A clr.w (a0) */
        if ((rd8(m, a2 + 0x0Cu) & 1u) == 0u) {                     /* 0x01035C..0x010362 btst.b #$0,$c(a2) ; bne.b $10368 */
            wr32(m, a2 + 0x34u, (uint32_t)(-(int32_t)rd32(m, a2 + 0x34u))); /* 0x010364 neg.l $34(a2) */
        }
        if (rd32(m, a2 + 8u) == 0u) {                              /* 0x010368..0x010370 tst.l $8(a2) ; bne.b $10384 */
            wr32(m, a2 + 0x3Cu, 0x00030000u);                      /* 0x010372 move.l #$30000,$3c(a2) */
            r->d[7] = 0xFFFFFFFFu;                                 /* 0x01037A moveq #$ff,d7 */
        }
        push_long(m, r, 0x00010388u);                              /* 0x010384 jsr $66de.w */
        return sKk_0066DE_to_yield(m, r);
    }

    if ((uint16_t)r->d[7] == 0u) {                                 /* 0x0101F6..0x0101F8 tst.w d7 ; bne.w $1029a */
        if (rd8(m, r->a[4] + 6u) == 1u) {                          /* 0x0101FC..0x010202 cmpi.b #$1,$6(a4) ; bne.b $10262 */
            if (Kk_010204(m, r) < 0) {                             /* script event 1 (own file, own captures) */
                return -1;
            }
        }
        d0w = rd16(m, r->a[4]);                                    /* 0x010262 move.w (a4),d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (rd16(m, a2 + 0x62u) == d0w) {                          /* 0x010266..0x01026A cmp.w $62(a2),d0 ; bne.b $10270 */
            r->a[1] += 0x0Cu;                                      /* 0x01026C lea.l $c(a1),a1 */
        }
        d0w = rd16(m, r->a[1] + 4u);                               /* 0x010270 move.w $4(a1),d0 */
        if ((rd8(m, a2 + 0x0Cu) & 1u) == 0u) {                     /* 0x010274..0x01027A btst.b #$0,$c(a2) ; bne.b $1027e */
            d0w = (uint16_t)(-(int16_t)d0w);                       /* 0x01027C neg.w d0 */
        }
        d0w = (uint16_t)(d0w + rd16(m, a2 + 4u));                  /* 0x01027E add.w $4(a2),d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, r->a[3] + 4u, d0w);                                /* 0x010282 move.w d0,$4(a3) */

        d0w = (uint16_t)(rd16(m, a2 + 8u) + rd16(m, r->a[1] + 6u));/* 0x010286..0x01028A move.w $8(a2),d0 ; add.w $6(a1),d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, r->a[3] + 8u, d0w);                                /* 0x01028E move.w d0,$8(a3) */

        r->a[0] = rd32(m, a2 + 0xAAu);                             /* 0x010292 movea.l $aa(a2),a0 */
        push_long(m, r, 0x0001029Au);                              /* 0x010296 jsr $75f8.w */
        if (Kk_0075F8(m, r) < 0) {
            return -1;
        }
    }

    if (rd16(m, a2 + 0x62u) == 0x0011u) {                              /* 0x01029A..0x0102A0 cmpi.w #$11,$62(a2) ; bne.b $102b4 */
        push_long(m, r, r->d[0]);                                  /* 0x0102A2 movem.l d0,-(a7) */
        r->d[0] = set_word(r->d[0], 0x0080u);                      /* 0x0102A6 move.w #$80,d0 */
        push_long(m, r, 0x000102B0u);                              /* 0x0102AA jsr $7c16.l */
        if (Kk_007C16(m, r) < 0) {
            return -1;
        }
        r->d[0] = rd32(m, r->a[7]);                                /* 0x0102B0 movem.l (a7)+,d0 */
        r->a[7] += 4u;
    }

    if ((uint16_t)r->d[6] == 0u) {                                 /* 0x0102B4..0x0102B6 tst.w d6 ; bne.b $102d0 */
        if (rd8(m, r->a[4] + 6u) == 3u) {                          /* 0x0102B8..0x0102BE cmpi.b #$3,$6(a4) ; bne.b $102fe */
            push_long(m, r, a2);                                   /* 0x0102C0 move.l a2,-(a7) */
            push_word(m, r, 0x005Cu);                              /* 0x0102C2 move.w #$5c,-(a7) */
            push_long(m, r, 0x000102CAu);                          /* 0x0102C6 jsr $cc4.w */
            if (Kk_000CC4(m, r) < 0) {
                return -1;
            }
            r->a[7] += 6u;                                         /* 0x0102CA addq.l #$6,a7 */
            r->d[6] = 0xFFFFFFFFu;                                     /* 0x0102CC..0x0102CE moveq #$ff,d6 ; bra.b $102fe */
        }
    } else if ((uint8_t)r->d[6] != 0xFEu) {                        /* 0x0102D0..0x0102D4 cmpi.b #$fe,d6 ; beq.b $102fe */
        if (rd8(m, r->a[4] + 6u) == 2u) {                          /* 0x0102D6..0x0102DC cmpi.b #$2,$6(a4) ; bne.b $102fe */
            push_long(m, r, a2);                                   /* 0x0102DE move.l a2,-(a7) */
            push_word(m, r, 0x005Bu);                              /* 0x0102E0 move.w #$5b,-(a7) */
            push_long(m, r, 0x000102E8u);                          /* 0x0102E4 jsr $cc4.w */
            if (Kk_000CC4(m, r) < 0) {
                return -1;
            }
            r->a[7] += 6u;                                         /* 0x0102E8 addq.l #$6,a7 */
            r->d[6] = 0xFFFFFFFEu;                                 /* 0x0102EA moveq #$fe,d6 */
            push_long(m, r, r->d[0]);                              /* 0x0102EC movem.l d0,-(a7) */
            r->d[0] = set_word(r->d[0], 0x0084u);                  /* 0x0102F0 move.w #$84,d0 */
            push_long(m, r, 0x000102FAu);                          /* 0x0102F4 jsr $7c16.l */
            if (Kk_007C16(m, r) < 0) {
                return -1;
            }
            r->d[0] = rd32(m, r->a[7]);                            /* 0x0102FA movem.l (a7)+,d0 */
            r->a[7] += 4u;
        }
    }

    r->a[7] -= 12u;                                                /* 0x0102FE movem.l d6/a1/a3,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[6]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[3]);
    push_long(m, r, 0x00010306u);                                  /* 0x010302 jsr $66de.w */
    return sKk_0066DE_to_yield(m, r);
}
