/* ROM 0x01B3B6: mid-loop fighter action body (finish sprite entry write, SFX 0x9F/0x9E, secondary sprite update, advance anim via 0x0066DE yielding at 0x000A86). */
#include "kk_auto.h"

/* 0x03C558 (inline copy with D0 high-word preserved): record active hitbox entry into A5+0x40F8 list. */
static void sKk_03C558_1b(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a2 = r->a[2], a5 = r->a[5];
    uint32_t d0 = (r->d[0] & 0xFFFF0000u) | 1u;
    uint32_t d1, a1;
    uint16_t d2, d3;

    if (rd8(m, a2 + 1u) & 0x40u)
        d0 = (d0 & 0xFFFF0000u) | 2u;
    r->d[0] = d0;
    d1 = rd32(m, a0 + 8u);
    r->d[1] = d1;
    if (d1 == 0u) {
        r->a[7] += 4u;
        return;
    }
    push_word(m, r, (uint16_t)r->d[3]);
    push_word(m, r, (uint16_t)r->d[2]);
    d2 = rd16(m, a2 + 4u);
    d3 = rd16(m, a2 + 8u);
    a0 = d1;
    a1 = rd32(m, a5 + 0x40F8u);
    wr16(m, a1 + 0u, (uint16_t)d0);
    wr32(m, a1 + 2u, a2);
    a1 += 6u;
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a0);
    a0 += 2u;
    wr16(m, a1, (uint16_t)d1);
    a1 += 2u;
    if (rd8(m, a2 + 0x0Cu) & 1u) {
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
    wr32(m, a5 + 0x40F8u, a1);
    wr8(m, a1, 0xFFu);
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, r->a[7] + 0u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, r->a[7] + 2u);
    r->a[7] += 8u;
}

/* 0x03C5DE (inline copy of kk_0066DE.c helper): record active attackbox entry into A5+0x42FC list. */
static void sKk_03C5DE_1b(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a2 = r->a[2], a5 = r->a[5];
    uint16_t d0 = 2u;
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

/* 0x0066DE yielding at 0x006906 jsr $a86.w. */
static int sKk_0066DE_yield_1b(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a4 = r->a[4], a5 = r->a[5], a3;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint16_t w;

    d0 = (d0 & 0xFFFF0000u) | rd16(m, a2 + 0x62u);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 1u);
L_66E4:
    wr16(m, a2 + 0x62u, (uint16_t)d0);
L_66E8:
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a4);
    if ((int16_t)(uint16_t)d1 < 0) {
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
        a3 = rd32(m, a2 + 0xAAu);
        if ((int8_t)rd8(m, a5 - 0x1E92u) == 0)
            wr16(m, a3, 0u);
        wr16(m, a3 + 0x0Au, 0u);
        wr16(m, a3 + 0x14u, 0u);
        wr16(m, a3 + 0x1Eu, 0u);
        r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
        r->a[3] = a3; r->a[4] = a4;
        r->a[7] += 4u;
        return 0;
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
        sKk_03C558_1b(m, r);
    }
    if ((rd8(m, a2) & 0x20u) != 0u) {
        r->a[0] = a4;
        push_long(m, r, 0x000068FEu);
        sKk_03C5DE_1b(m, r);
    }
    wr8(m, a5 + 0x3C24u, 0xFFu);

    push_word(m, r, 1u);
    push_long(m, r, 0x0000690Au);
    r->pc = 0x000A86u;
    return 1;
}

int Kk_01B3B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w, d1w, d7w;
    int rc;

    switch (r->pc) {
    case 0x01B3B6u:
        goto L_01B3B6;
    default:
        return -1;
    }

L_01B3B6:
    d1w = (uint16_t)((r->d[1] & 0xFFFFu) ^ (r->d[2] & 0xFFFFu));   /* 0x01B3B6 eor.w d2,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    wr16(m, r->a[0], d1w);                                         /* 0x01B3B8 move.w d1,(a0) */
    d7w = (uint16_t)((r->d[7] & 0xFFFFu) + 1u);                    /* 0x01B3BA addq.w #$1,d7 */
    if ((int16_t)d7w >= 8) {                                       /* 0x01B3BC..0x01B3C0 cmpi.w #$8,d7 ; blt.b $1b3c4 */
        r->d[7] = 0u;                                              /* 0x01B3C2 moveq #$0,d7 */
    } else {
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
    }

    if ((rd8(m, a2 + 3u) & 0x08u) == 0u &&                         /* 0x01B3C4..0x01B3CA btst.b #$3,$3(a2) ; bne.b $1b3ea */
        rd16(m, r->a[4] + 0x0Cu) != 0u) {                          /* 0x01B3CC..0x01B3D0 tst.w $c(a4) ; beq.b $1b3ea */
        push_long(m, r, r->d[0]);                                  /* 0x01B3D2 movem.l d0,-(a7) */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x009Fu;               /* 0x01B3D6 move.w #$9f,d0 */
        push_long(m, r, 0x0001B3E0u);                              /* 0x01B3DA jsr $7c16.l */
        if (Kk_007C16(m, r) < 0) {
            return -1;
        }
        r->d[0] = rd32(m, r->a[7]);                                /* 0x01B3E0 movem.l (a7)+,d0 */
        r->a[7] += 4u;
        wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) | 0x08u));       /* 0x01B3E4 bset.b #$3,$3(a2) */
    }

    if (rd16(m, a2 + 0x62u) == (uint16_t)(r->d[6] & 0xFFFFu)) {    /* 0x01B3EA..0x01B3EE cmp.w $62(a2),d6 ; bne.b $1b402 */
        push_long(m, r, r->d[0]);                                  /* 0x01B3F0 movem.l d0,-(a7) */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x009Eu;               /* 0x01B3F4 move.w #$9e,d0 */
        push_long(m, r, 0x0001B3FEu);                              /* 0x01B3F8 jsr $7c16.l */
        if (Kk_007C16(m, r) < 0) {
            return -1;
        }
        r->d[0] = rd32(m, r->a[7]);                                /* 0x01B3FE movem.l (a7)+,d0 */
        r->a[7] += 4u;
    }

    if ((int16_t)rd16(m, a2 + 0x5Au) >= 0x67 &&                    /* 0x01B402..0x01B408 cmpi.w #$67,$5a(a2) ; blt.b $1b442 */
        (rd16(m, r->a[3]) & 0x8000u) == 0u) {                      /* 0x01B40A..0x01B40C tst.w (a3) ; bmi.b $1b442 */
        uint32_t a0;
        d0w = rd16(m, r->a[4]);                                    /* 0x01B40E move.w $0(a4),d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        if (d0w == rd16(m, a2 + 0x62u)) {                          /* 0x01B412..0x01B416 cmp.w $62(a2),d0 ; bne.b $1b41a */
            r->a[3] += 2u;                                         /* 0x01B418 addq.w #$2,a3 */
        }
        a0 = rd32(m, a2 + 0xAAu) + 0x0Au;                          /* 0x01B41A..0x01B41E movea.l $aa(a2),a0 ; adda.w #$a,a0 */
        r->a[0] = a0;
        d0w = rd16(m, r->a[3]);                                    /* 0x01B422 move.w (a3),d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        if ((int16_t)d0w > 0) {                                    /* 0x01B424 ble.b $1b442 */
            d0w = (uint16_t)(d0w + rd16(m, a2 + 0x16u));           /* 0x01B426 add.w $16(a2),d0 */
            wr16(m, a0, d0w); a0 += 2u;                            /* 0x01B42A move.w d0,(a0)+ */
            wr16(m, a0, 0u); a0 += 2u;                             /* 0x01B42C move.w #$0,(a0)+ */
            wr16(m, a0, 0u); a0 += 2u;                             /* 0x01B430 move.w #$0,(a0)+ */
            wr16(m, a0, 0x000Bu); a0 += 2u;                        /* 0x01B434 move.w #$b,(a0)+ */
            d0w = (uint16_t)(0x003Au | rd16(m, a2 + 0x0Cu));       /* 0x01B438..0x01B43C move.w #$3a,d0 ; or.w $c(a2),d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
            wr16(m, a0, d0w);                                      /* 0x01B440 move.w d0,(a0) */
            r->a[0] = a0;
        }
    }

    push_long(m, r, r->a[3]);                                      /* 0x01B442 movem.l d6/a1/a3,-(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x0001B44Au);                                  /* 0x01B446 jsr $66de.w */
    rc = sKk_0066DE_yield_1b(m, r);
    if (rc < 0) {
        return -1;
    }
    if (rc > 0) {
        return 0;                                                  /* yielded at 0x000A86 */
    }
    r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;                     /* 0x01B44A movem.l (a7)+,d6/a1/a3 */
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->pc = 0x01B370u;                                             /* 0x01B44E bra.w $1b370 */
    return 0;
}
