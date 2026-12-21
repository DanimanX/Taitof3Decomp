/* ROM 0x0117FC: Fighter throw/grab sequence controller (animates thrown opponent and yields via 0x0066DE). */
#include "kk_auto.h"

/* ROM 0x000C34: deactivate task slots matching arg0 via Kk_000B56, then allocate from front with flags 0xFFFF. */
static int sKk_000C34(const f3mem_t *m, f3regs_t *r)
{
    uint16_t id = rd16(m, r->a[7] + 4u);
    uint32_t sp, a6, d1, a0, tbl;
    uint16_t d0_w;
    int16_t cnt;

    push_word(m, r, id);                                           /* 0x000C34 move.w $4(a7),-(a7) */
    push_long(m, r, 0x00000C3Cu);                                  /* 0x000C38 jsr $b56(pc) */
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x000C3C addq.l #$2,a7 */

    sp = r->a[7];
    a6 = r->a[6];
    d1 = r->d[1];
    d0_w = (uint16_t)r->d[0];
    a0 = r->a[0];

    r->a[7] = sp - 4u;                                             /* 0x000C3E move.l a6,-(a7) */
    wr32(m, r->a[7], a6);
    a6 = 0x00408162u;                                              /* 0x000C40 lea.l $408162.l,a6 */
    r->a[7] -= 4u;                                                 /* 0x000C46 move.l d1,-(a7) */
    wr32(m, r->a[7], d1);
    d1 = 0xFFFFFFFFu;                                              /* 0x000C48 moveq #$ff,d1 */

    while (rd16(m, a6) != 0u) {                                    /* 0x000C4A bra.b $c62 ; 0x000C62 */
        a6 += 0x200u;                                              /* 0x000C66 lea.l $200(a6),a6 */
        if (a6 >= 0x0040E162u) {                                   /* 0x000C6A..0x000C70 */
            r->d[1] = rd32(m, r->a[7]);
            r->a[6] = rd32(m, r->a[7] + 4u);
            r->a[7] = sp + 4u;
            return 0;
        }
    }

    r->a[7] -= 2u;                                                 /* 0x000C78 move.w d0,-(a7) */
    wr16(m, r->a[7], d0_w);
    d0_w = rd16(m, r->a[7] + 0x0Eu);                               /* 0x000C7A move.w $e(a7),d0 */
    r->a[7] -= 4u;                                                 /* 0x000C7E move.l a0,-(a7) */
    wr32(m, r->a[7], a0);

    wr16(m, a6, 0xFF01u); a6 += 2u;                                /* 0x000C80 */
    a0 = a6 + 0x1BAu;                                              /* 0x000C84 */
    wr32(m, a6, a0); a6 += 4u;                                     /* 0x000C88 */
    wr16(m, a6, d0_w); a6 += 2u;                                   /* 0x000C8A */
    wr32(m, a6, 0u);                                               /* 0x000C8C */
    wr16(m, a6 + 6u, (uint16_t)d1);                                /* 0x000C8E */

    tbl = (uint32_t)(0x00000FF6 + (int32_t)(int16_t)d0_w * 4);     /* 0x000C92 */
    cnt = 0x000E;                                                  /* 0x000C98 */
    do {
        wr32(m, a0, 0u); a0 += 4u;                                 /* 0x000C9C */
    } while (--cnt != -1);                                         /* 0x000C9E */

    wr32(m, a0 - 8u, 0x00410000u);                                 /* 0x000CA2 */
    wr32(m, a0, rd32(m, tbl)); a0 += 4u;                           /* 0x000CAA */
    wr32(m, a0, rd32(m, r->a[7] + 0x14u));                         /* 0x000CAC */

    r->a[0] = rd32(m, r->a[7]);                                    /* 0x000CB0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 4u));            /* 0x000CB2 */
    r->d[1] = rd32(m, r->a[7] + 6u);                               /* 0x000CB4 */
    r->a[6] = rd32(m, r->a[7] + 10u);                              /* 0x000CB6 */
    r->a[7] = sp + 4u;                                             /* 0x000CB8 rts */
    return 0;
}

/* ROM 0x03C558: record active hitbox entry into A5+0x40F8 list. */
static void sKk_03C558(const f3mem_t *m, f3regs_t *r)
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

/* ROM 0x03C5DE: record active attackbox entry into A5+0x42FC list. */
static void sKk_03C5DE(const f3mem_t *m, f3regs_t *r)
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

/* ROM 0x0066DE: advance fighter animation script (A4) and yield at 0x006906 (returns 1 on yield, 0 on rts). */
static int sKk_0066DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a4 = r->a[4], a5 = r->a[5], a3;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint16_t w;

    d0 = (d0 & 0xFFFF0000u) | rd16(m, a2 + 0x62u);                 /* 0x0066DE move.w $62(a2),d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 1u);       /* 0x0066E2 addq.w #$1,d0 */
L_66E4:
    wr16(m, a2 + 0x62u, (uint16_t)d0);                             /* 0x0066E4 move.w d0,$62(a2) */
L_66E8:
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a4);                         /* 0x0066E8 move.w (a4),d1 */
    if ((int16_t)(uint16_t)d1 < 0) {                               /* 0x0066EA bpl.b $6742 */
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
    wr8(m, a5 + 0x3C24u, 0xFFu);

    push_word(m, r, 1u);                                           /* 0x006902 move.w #$1,-(a7) */
    push_long(m, r, 0x0000690Au);                                  /* 0x006906 jsr $a86.w */
    r->pc = 0x000A86u;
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

int Kk_0117FC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1, a2, a3, a4;
    uint16_t d0w, d5w;
    int rc;

    switch (r->pc) {
    case 0x0117FCu: goto L_0117FC;
    case 0x01193Au: goto L_01193A;
    case 0x011A34u: goto L_011A34;
    default: return -1;
    }

L_0117FC:
    a2 = r->a[2];
    a3 = r->a[3];
    wr16(m, a2 + 0x5Au, 0x005Bu);                                  /* 0x0117FC move.w #$5b,$5a(a2) */
    push_long(m, r, 0x00011806u);                                  /* 0x011802 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }
    push_long(m, r, r->d[0]);                                      /* 0x011806 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], rd16(m, a3 + 0x14u));              /* 0x01180A move.w $14(a3),d0 */
    push_long(m, r, 0x00011814u);                                  /* 0x01180E jsr $7c2e.l */
    if (Kk_007C2E(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                     /* 0x011814 movem.l (a7)+,d0 */
    push_long(m, r, r->d[0]);                                      /* 0x011818 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00B2u);                          /* 0x01181C move.w #$b2,d0 */
    push_long(m, r, 0x00011826u);                                  /* 0x011820 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                     /* 0x011826 movem.l (a7)+,d0 */
    wr8(m, a3 + 0u, (uint8_t)(rd8(m, a3 + 0u) | 0x04u));           /* 0x01182A bset.b #$2,$0(a3) */
    wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) | 0x04u));           /* 0x011830 bset.b #$2,$2(a2) */
    wr32(m, a3 + 4u, rd32(m, a2 + 4u));                            /* 0x011836 move.l $4(a2),$4(a3) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x01183C clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x011840 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x011844 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x011848 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x01184C clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x011850 move.w #$b,$10(a2) */
    wr16(m, a3 + 0x10u, 0x0009u);                                  /* 0x011856 move.w #$9,$10(a3) */
    wr16(m, a3 + 0x0Cu, rd16(m, a2 + 0x0Cu));                      /* 0x01185C move.w $c(a2),$c(a3) */
    wr16(m, a3 + 0x1Au, 0x0022u);                                  /* 0x011862 move.w #$22,$1a(a3) */
    wr16(m, a2 + 0x1Eu, 0u);                                       /* 0x011868 clr.w $1e(a2) */
    r->d[7] = 0u;                                                  /* 0x01186C moveq #$0,d7 */
    wr8(m, a5 + 0x6174u, 0xFFu);                                   /* 0x01186E st.b $6174(a5) */
    if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                         /* 0x011872..0x011878 */
        wr32(m, a3 + 4u, rd32(m, a3 + 4u) + 0xFFE40000u);          /* 0x01187A addi.l #$ffe40000,$4(a3) */
    } else {
        wr32(m, a3 + 4u, rd32(m, a3 + 4u) + 0x001C0000u);          /* 0x011884 addi.l #$1c0000,$4(a3) */
    }
    wr32(m, a2 + 4u, rd32(m, a3 + 4u));                            /* 0x01188C move.l $4(a3),$4(a2) */
    goto L_011892;

L_01193A:
    r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;                     /* 0x01193A movem.l (a7)+,d6/a1/a3 */
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[7]); r->a[7] += 4u;

L_011892:
    a1 = r->a[1];
    a2 = r->a[2];
    a3 = r->a[3];
    a4 = r->a[4];
    d0w = rd16(m, a4);                                             /* 0x011892 move.w $0(a4),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == rd16(m, a2 + 0x62u)) {                              /* 0x011896..0x01189A */
        a1 += 0x0Eu;                                               /* 0x01189C lea.l $e(a1),a1 */
        r->a[1] = a1;
        if ((int16_t)rd16(m, a1) < 0) {                            /* 0x0118A0..0x0118A2 */
            goto L_011942;
        }
        d0w = rd16(m, a1 + 0x0Cu);                                 /* 0x0118A6 move.w $c(a1),d0 */
        if ((rd8(m, a2 + 0x0Cu) & 1u) == 0u) {                     /* 0x0118AA..0x0118B0 */
            d0w = (uint16_t)(-(int16_t)d0w);                       /* 0x0118B2 neg.w d0 */
        }
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a2 + 4u, (uint16_t)(rd16(m, a2 + 4u) + d0w));      /* 0x0118B4 add.w d0,$4(a2) */
        r->d[1] = 0x00120000u;                                     /* 0x0118B8 move.l #$120000,d1 */
        push_long(m, r, 0x000118C2u);                              /* 0x0118BE jsr $7a12.w */
        if (Kk_007A12(m, r) < 0) {
            return -1;
        }
        if ((r->sr & 0x0004u) == 0u) {                             /* 0x0118C2 beq.b $118c8 */
            wr32(m, a2 + 4u, rd32(m, a2 + 4u) + r->d[2]);          /* 0x0118C4 add.l d2,$4(a2) */
        }
        wr16(m, a2 + 8u, rd16(m, a1 + 6u));                        /* 0x0118C8 move.w $6(a1),$8(a2) */
    }
    wr16(m, a2 + 0x1Cu, rd16(m, a1 + 8u));                         /* 0x0118CE move.w $8(a1),$1c(a2) */
    a0 = rd32(m, a2 + 0xAAu);                                      /* 0x0118D4 movea.l $aa(a2),a0 */
    r->a[0] = a0;
    push_long(m, r, 0x000118DCu);                                  /* 0x0118D8 jsr $11a52(pc) */
    if (Kk_011A52(m, r) < 0) {
        return -1;
    }
    d0w = rd16(m, a2 + 4u);                                        /* 0x0118DC move.w $4(a2),d0 */
    if ((rd8(m, a2 + 0x0Cu) & 1u) == 0u) {                         /* 0x0118E0..0x0118E6 */
        d0w = (uint16_t)(d0w + rd16(m, a1 + 4u));                  /* 0x0118E8 add.w $4(a1),d0 */
    } else {
        d0w = (uint16_t)(d0w - rd16(m, a1 + 4u));                  /* 0x0118EE sub.w $4(a1),d0 */
    }
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a3 + 4u, d0w);                                         /* 0x0118F2 move.w d0,$4(a3) */
    if (rd8(m, a5 + 0x3C24u) == 0u) {                              /* 0x0118F6..0x0118FA */
        d0w = (uint16_t)(rd16(m, a1) + rd16(m, a3 + 0x16u));       /* 0x0118FC..0x0118FE */
        wr16(m, a0, d0w); a0 += 2u;                                /* 0x011902 */
        d0w = (uint16_t)(rd16(m, a3 + 4u) - rd16(m, a2 + 4u));     /* 0x011904..0x011908 */
        wr16(m, a0, d0w); a0 += 2u;                                /* 0x01190C */
        wr16(m, a2 + 0xAEu, rd16(m, a3 + 4u));                     /* 0x01190E */
        d0w = (uint16_t)(rd16(m, a3 + 8u) - rd16(m, a2 + 8u));     /* 0x011914..0x011918 */
        wr16(m, a0, d0w); a0 += 2u;                                /* 0x01191C */
        wr16(m, a0, rd16(m, a3 + 0x10u)); a0 += 2u;                /* 0x01191E */
        d5w = (uint16_t)(rd16(m, a3 + 0x12u) | rd16(m, a2 + 0x0Cu)); /* 0x011922..0x011926 */
        r->d[1] = set_word(r->d[1], rd16(m, a1 + 2u));             /* 0x01192A */
        d5w ^= (uint16_t)r->d[1];                                  /* 0x01192E */
        wr16(m, a0, d5w);                                          /* 0x011930 */
        r->d[0] = set_word(r->d[0], d0w);
        r->d[5] = set_word(r->d[5], d5w);
        r->a[0] = a0;
    }
    push_long(m, r, r->a[3]);                                      /* 0x011932 movem.l d6/a1/a3,-(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x0001193Au);                                  /* 0x011936 jsr $66de.w */
    rc = sKk_0066DE(m, r);
    if (rc != 0) {
        return rc > 0 ? 0 : -1;
    }
    goto L_01193A;

L_011942:
    push_long(m, r, r->d[0]);                                      /* 0x011942 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x0039u);                          /* 0x011946 move.w #$39,d0 */
    push_long(m, r, 0x00011950u);                                  /* 0x01194A jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                     /* 0x011950 movem.l (a7)+,d0 */
    push_long(m, r, r->d[0]);                                      /* 0x011954 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00B2u);                          /* 0x011958 move.w #$b2,d0 */
    push_long(m, r, 0x00011962u);                                  /* 0x01195C jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                     /* 0x011962 movem.l (a7)+,d0 */
    d0w = rd16(m, a1 + 2u);                                        /* 0x011966 move.w $2(a1),d0 */
    if ((rd8(m, a2 + 0x0Cu) & 1u) == 0u) {                         /* 0x01196A..0x011970 */
        d0w = (uint16_t)(-(int16_t)d0w);                           /* 0x011972 neg.w d0 */
    }
    d0w = (uint16_t)(d0w + rd16(m, a3 + 4u));                      /* 0x011974 add.w $4(a3),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a2 + 4u, d0w);                                         /* 0x011978 move.w d0,$4(a2) */
    a1 += 4u;                                                      /* 0x01197C lea.l $4(a1),a1 */
    r->a[1] = a1;
    wr32(m, a2 + 8u, 0u);                                          /* 0x011980 clr.l $8(a2) */
    goto L_011A1E;

L_011A34:
    r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;                     /* 0x011A34 movem.l (a7)+,d6/a1/a3 */
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[7]); r->a[7] += 4u;
    if ((uint16_t)r->d[7] == 0xFFFFu) {                            /* 0x011A38..0x011A3C */
        r->d[7] = 0xFFFFFFFEu;                                     /* 0x011A40 moveq #$fe,d7 */
        wr8(m, r->a[2] + 2u, (uint8_t)(rd8(m, r->a[2] + 2u) & ~0x04u)); /* 0x011A42 bclr.b #$2,$2(a2) */
        wr16(m, r->a[2] + 0x1Cu, rd16(m, r->a[2] + 0xBCu));        /* 0x011A48 move.w $bc(a2),$1c(a2) */
    }

    a1 = r->a[1];
    a2 = r->a[2];
    a3 = r->a[3];
    a4 = r->a[4];
    if (rd16(m, a2 + 0x5Eu) != 0u) {                               /* 0x011988..0x01198C */
        wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x01u));      /* 0x01198E bclr.b #$0,$3(a2) */
        wr16(m, a2 + 0x5Eu, 0u);                                   /* 0x011994 clr.w $5e(a2) */
        push_long(m, r, 0x0001199Cu);                              /* 0x011998 jsr $76f6.w */
        if (Kk_0076F6(m, r) < 0) {
            return -1;
        }
        r->pc = 0x0103D4u;                                         /* 0x01199C bra.w $103d4 */
        return 0;
    }
    if ((uint16_t)r->d[7] == 0u) {                                 /* 0x0119A0..0x0119A2 */
        if (rd8(m, a4 + 6u) == 1u) {                               /* 0x0119A6..0x0119AC */
            r->a[0] = a4;                                          /* 0x0119AE movea.l a4,a0 */
            push_long(m, r, a1);                                   /* 0x0119B0 movem.l a1,-(a7) */
            r->a[1] = rd32(m, a2 + 0x6Cu);                         /* 0x0119B4 movea.l $6c(a2),a1 */
            push_long(m, r, 0x000119BEu);                          /* 0x0119B8 jsr $3cf3e.l */
            if (Kk_03CF3E(m, r) < 0) {
                return -1;
            }
            a1 = rd32(m, r->a[7]); r->a[7] += 4u;                  /* 0x0119BE movem.l (a7)+,a1 */
            r->a[1] = a1;
            d0w = rd16(m, a1 + 4u);                                /* 0x0119C2 move.w $4(a1),d0 */
            if ((rd8(m, a2 + 0x0Cu) & 1u) == 0u) {                 /* 0x0119C6..0x0119CC */
                d0w = (uint16_t)(-(int16_t)d0w);                   /* 0x0119CE neg.w d0 */
            }
            d0w = (uint16_t)(d0w + rd16(m, a2 + 4u));              /* 0x0119D0 add.w $4(a2),d0 */
            wr16(m, a3 + 4u, d0w);                                 /* 0x0119D4 move.w d0,$4(a3) */
            d0w = (uint16_t)(rd16(m, a3 + 8u) + rd16(m, a1 + 6u)); /* 0x0119D8..0x0119DC */
            wr16(m, a3 + 8u, d0w);                                 /* 0x0119E0 move.w d0,$8(a3) */
            r->d[0] = set_word(r->d[0], 0x0032u);                  /* 0x0119E4 move.w #$32,d0 */
            wr16(m, a3 + 0xEAu, (uint16_t)(rd16(m, a3 + 0xEAu) + 0x0032u)); /* 0x0119E8 jsr $7c68.w */
            r->d[0] = set_word(r->d[0], 0x003Cu);                  /* 0x0119EC move.w #$3c,d0 */
            push_long(m, r, 0x000119F4u);                          /* 0x0119F0 jsr $7c6e.w */
            if (Kk_007C6E(m, r) < 0) {
                return -1;
            }
            push_long(m, r, a3);                                   /* 0x0119F4 move.l a3,-(a7) */
            push_word(m, r, rd16(m, a3 + 0x14u));                  /* 0x0119F6 move.w $14(a3),-(a7) */
            push_long(m, r, 0x000119FEu);                          /* 0x0119FA jsr $c34.w */
            if (sKk_000C34(m, r) < 0) {
                return -1;
            }
            r->a[7] += 6u;                                         /* 0x0119FE addq.l #$6,a7 */
            wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));              /* 0x011A00 move.w $20(a2),$1e(a2) */
            r->d[7] = 0xFFFFFFFFu;                                 /* 0x011A06 moveq #$ff,d7 */
            wr8(m, a5 + 0x3C25u, 0xFFu);                           /* 0x011A08 st.b $3c25(a5) */
            wr8(m, a5 + 0x6174u, 0u);                              /* 0x011A0C sf.b $6174(a5) */
        }
        d0w = rd16(m, a4);                                         /* 0x011A10 move.w $0(a4),d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == rd16(m, a2 + 0x62u)) {                          /* 0x011A14..0x011A18 */
            a1 += 0x0Cu;                                           /* 0x011A1A lea.l $c(a1),a1 */
            r->a[1] = a1;
        }
L_011A1E:
        wr16(m, a2 + 0x1Cu, rd16(m, a1 + 8u));                     /* 0x011A1E move.w $8(a1),$1c(a2) */
        r->a[0] = rd32(m, a2 + 0xAAu);                             /* 0x011A24 movea.l $aa(a2),a0 */
        push_long(m, r, 0x00011A2Cu);                              /* 0x011A28 jsr $75f8.w */
        if (Kk_0075F8(m, r) < 0) {
            return -1;
        }
    }
    push_long(m, r, r->a[3]);                                      /* 0x011A2C movem.l d6/a1/a3,-(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x00011A34u);                                  /* 0x011A30 jsr $66de.w */
    rc = sKk_0066DE(m, r);
    if (rc != 0) {
        return rc > 0 ? 0 : -1;
    }
    goto L_011A34;
}
