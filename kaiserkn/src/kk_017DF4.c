/* ROM 0x017DF4: knock-back/launch state of fighter A2 (velocities in D5-D7): play the A4 script until its launch
 * frame, set the velocities, animate while rising, then fall until landed and jump to 0x005A74. */
#include "kk_auto.h"

/* Local copy of 0x0066DE and its callees: kaiserkn/src/kk_0066DE.c keeps D0 of 0x03C558 in 16 bits, which loses the
 * `swap d0` of the non-mirrored hitbox branch (first reached by these captures). */

/* ROM 0x03C558: record active hitbox entry into the A5+0x40F8 list. */
static void hit_017DF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a2 = r->a[2], a5 = r->a[5];
    uint32_t d0 = (r->d[0] & 0xFFFF0000u) | 1u;                     /* 0x03C558 */
    uint32_t d1, a1;
    uint16_t d2, d3;

    if (rd8(m, a2 + 1u) & 0x40u)                                    /* 0x03C55C */
        d0 = (d0 & 0xFFFF0000u) | 2u;                               /* 0x03C564 */
    r->d[0] = d0;
    d1 = rd32(m, a0 + 8u);                                          /* 0x03C568 */
    r->d[1] = d1;
    if (d1 == 0u) {                                                 /* 0x03C56C */
        r->a[7] += 4u;
        return;
    }
    push_word(m, r, (uint16_t)r->d[3]);                             /* 0x03C56E */
    push_word(m, r, (uint16_t)r->d[2]);                             /* 0x03C570 */
    d2 = rd16(m, a2 + 4u);
    d3 = rd16(m, a2 + 8u);
    a0 = d1;
    a1 = rd32(m, a5 + 0x40F8u);                                     /* 0x03C57C */
    wr16(m, a1, (uint16_t)d0);
    wr32(m, a1 + 2u, a2);
    a1 += 6u;
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a0); a0 += 2u;                /* 0x03C58A */
    wr16(m, a1, (uint16_t)d1); a1 += 2u;
    if (rd8(m, a2 + 0x0Cu) & 1u) {                                  /* 0x03C58E */
        do {
            wr32(m, a1, rd32(m, a0)); a0 += 4u; a1 += 4u;           /* 0x03C596 */
            wr16(m, a1 - 4u, (uint16_t)(rd16(m, a1 - 4u) + d2));
            wr32(m, a1, rd32(m, a0)); a0 += 4u; a1 += 4u;
            wr16(m, a1 - 4u, (uint16_t)(rd16(m, a1 - 4u) + d3));
            d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 - 1u);
        } while ((uint16_t)d1 != 0xFFFFu);
    } else {
        do {
            uint16_t w = (uint16_t)(0u - rd16(m, a0)); a0 += 2u;    /* 0x03C5A8 */
            w = (uint16_t)(w - rd16(m, a0));                        /* 0x03C5AC */
            w = (uint16_t)(w + d2);
            d0 = (d0 & 0xFFFF0000u) | w;
            d0 = (d0 << 16) | (d0 >> 16);                           /* 0x03C5B0 swap d0 */
            d0 = (d0 & 0xFFFF0000u) | rd16(m, a0); a0 += 2u;
            wr32(m, a1, d0); a1 += 4u;                              /* 0x03C5B4 */
            wr32(m, a1, rd32(m, a0)); a0 += 4u; a1 += 4u;
            wr16(m, a1 - 4u, (uint16_t)(rd16(m, a1 - 4u) + d3));
            d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 - 1u);
        } while ((uint16_t)d1 != 0xFFFFu);
    }
    wr32(m, a5 + 0x40F8u, a1);                                      /* 0x03C5C0 */
    wr8(m, a1, 0xFFu);
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, r->a[7]);           /* 0x03C5C6 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, r->a[7] + 2u);
    r->a[7] += 8u;
}

/* 0x03C5DE (as in src/kk_0066DE.c): record active attackbox entry into the A5+0x42FC list. */
static void atk_017DF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a2 = r->a[2], a5 = r->a[5];
    uint16_t d0 = 2u;
    uint32_t d1, a1, saved_a1;

    if (rd8(m, a2 + 1u) & 0x40u)
        d0 = 1u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    d1 = (r->d[1] & 0xFFFF0000u) | rd16(m, a2 + 0x54u);             /* 0x03C5EE */
    d0 ^= (uint16_t)d1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = d1;
    if (d0 == 0u) {
        r->a[7] += 4u;
        return;
    }
    d1 = rd32(m, a0 + 0x0Cu);                                       /* 0x03C5F6 */
    r->d[1] = d1;
    if (d1 == 0u) {
        r->a[7] += 4u;
        return;
    }
    d1 = 0u;
    a1 = rd32(m, a5 + 0x42FCu);                                     /* 0x03C5FE */
    push_long(m, r, a1);
    saved_a1 = a1;
    if (rd8(m, a0 + 0x12u) & 0x40u) {                               /* 0x03C604 */
        uint32_t a3;
        push_long(m, r, r->a[3]);
        a3 = a5 + 0x42F4u;
        d1 = 0xFFFF0000u | (uint16_t)(0xFFFFu - rd16(m, a2 + 0x62u)); /* 0x03C614 */
        for (;;) {
            a3 += 0x0Cu;
            if (a1 == a3)
                break;
            if ((uint16_t)d1 <= rd16(m, a3 + 2u))                    /* 0x03C620 */
                continue;
            while (a1 != a3) {
                a1 -= 4u; wr32(m, a1 + 12u, rd32(m, a1));
                a1 -= 4u; wr32(m, a1 + 12u, rd32(m, a1));
                a1 -= 4u; wr32(m, a1 + 12u, rd32(m, a1));
            }
            break;
        }
        r->a[3] = rd32(m, r->a[7]);                                 /* 0x03C636 */
        r->a[7] += 4u;
    }
    wr16(m, a1, d0);                                                /* 0x03C638 */
    wr16(m, a1 + 2u, (uint16_t)d1);
    wr32(m, a1 + 4u, a2);
    wr32(m, a1 + 8u, a0);
    a1 = saved_a1 + 0x0Cu;
    r->a[7] += 4u;
    wr32(m, a5 + 0x42FCu, a1);                                      /* 0x03C64C */
    wr8(m, a1, 0xFFu);
    r->d[1] = d1;
    r->a[1] = a1;
    r->a[7] += 4u;
}

/* jsr $66de(pc), 0x0066DE: 0 = returned by rts, 1 = yielded (jsr $a86 at 0x006906), -1 = callee not translated */
static int tick_017DF4(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t a2 = r->a[2], a4, a5 = r->a[5], a3;
    uint32_t d0, d1, d2;
    uint16_t w;

    push_long(m, r, ret);
    a4 = r->a[4]; d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2];

    d0 = (d0 & 0xFFFF0000u) | rd16(m, a2 + 0x62u);                  /* 0x0066DE */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + 1u);                  /* 0x0066E2 */
L_66E4:
    wr16(m, a2 + 0x62u, (uint16_t)d0);
L_66E8:
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a4);
    if ((int16_t)d1 < 0) {                                          /* 0x0066EA */
        uint16_t nd1 = (uint16_t)(0u - d1);
        d1 = (d1 & 0xFFFF0000u) | nd1;
        if (nd1 == 2u) {
            d0 = 0u;                                                /* 0x006700 */
            a4 = rd32(m, a4 + 2u);
            if (rd8(m, a4 + 0x10u) & 4u)
                wr16(m, a2 + 0x54u, 0u);
            goto L_66E4;
        }
        if ((int16_t)nd1 > 2) {                                     /* 0x006714 */
            d0 = (d0 & 0xFFFF0000u) | 0x01F4u;
            d2 = rd32(m, a4 - 4u);
            a4 -= d2 != 0u ? 0x1Au : 0x10u;
            if (rd8(m, a4 + 0x10u) & 4u)
                wr16(m, a2 + 0x54u, 0u);
            goto L_66E4;
        }
        wr16(m, a2 + 0x5Eu, 0xFFFFu);                               /* 0x0066F6 */
        a3 = rd32(m, a2 + 0xAAu);                                   /* 0x0069D0 */
        if (rd8(m, a5 - 0x1E92u) == 0u)
            wr16(m, a3, 0u);
        wr16(m, a3 + 0x0Au, 0u);
        wr16(m, a3 + 0x14u, 0u);
        wr16(m, a3 + 0x1Eu, 0u);
        r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
        r->a[3] = a3; r->a[4] = a4;
        r->a[7] += 4u;                                              /* 0x0069E8 rts */
        return 0;
    }

    if ((int16_t)d0 > (int16_t)d1) {                                /* 0x006742 */
        d2 = rd32(m, a4 + 0x0Cu);
        if (d2 != 0u) {
            a4 += 0x1Au;
            if ((int16_t)rd16(m, a4) < 0)
                goto L_66E8;
            if (rd8(m, a4 + 0x10u) & 4u)
                wr16(m, a2 + 0x54u, 0u);
            goto L_66E8;
        }
        a4 += 0x10u;                                                /* 0x006762 */
        if ((int16_t)rd16(m, a4) < 0)
            goto L_66E8;
        d2 = rd32(m, a4 + 0x0Cu);
        if (d2 == 0u)
            goto L_66E8;
        if (rd8(m, a4 + 0x10u) & 4u)
            wr16(m, a2 + 0x54u, 0u);
        goto L_66E8;
    }

    wr8(m, a2, rd8(m, a4 + 7u));                                    /* 0x006786 */
    if (rd16(m, a2 + 0x64u) == 0u) {
        d2 = rd32(m, a2 + 0x7Cu);
        if (d2 != 0u) {
            wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d2);                /* 0x00679A */
            d1 = d2 + rd32(m, a2 + 0x80u);
            if ((int32_t)(d1 ^ d2) < 0) {
                d1 = 0u;
                wr32(m, a2 + 0x80u, 0u);
            }
            wr32(m, a2 + 0x7Cu, d1);
            wr8(m, a2 + 1u, rd8(m, a2 + 1u) & 0xFCu);
            r->d[0] = d0; r->d[1] = 0x00120000u; r->d[2] = d2; r->a[4] = a4;
            push_long(m, r, 0x000067C2u);                           /* 0x0067BE */
            if (Kk_007A12(m, r) < 0)
                return -1;
            d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2];
            if (d2 != 0u) {
                wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d2);
                if ((rd8(m, a2 + 1u) & 0x10u) == 0u) {
                    uint32_t opp = rd32(m, a2 + 0x6Cu);
                    uint8_t fl = (rd8(m, opp + 1u) | rd8(m, a2 + 1u)) & 3u;
                    w = (uint16_t)(fl - 3u);                        /* 0x0067E0 */
                    d0 = (d0 & 0xFFFF0000u) | w;
                    if (w != 0u)
                        wr32(m, opp + 4u, rd32(m, opp + 4u) + d2);
                }
            }
        }
        d1 = rd32(m, a2 + 0x34u);                                   /* 0x0067EC */
        wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d1);
        d1 = rd32(m, a2 + 0x38u);
        wr32(m, a2 + 0x34u, rd32(m, a2 + 0x34u) + d1);
        d1 = rd32(m, a2 + 0x3Cu);
        {
            uint32_t y = rd32(m, a2 + 8u) + d1;                     /* 0x006800 */
            wr32(m, a2 + 8u, y);
            if ((int32_t)y < 0)
                wr32(m, a2 + 8u, 0u);
        }
    }

    d1 = rd32(m, a2 + 0x40u);                                       /* 0x00680A */
    wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x3Cu) + d1);
    r->d[6] = 0u;
    wr8(m, a2 + 1u, rd8(m, a2 + 1u) & 0xFCu);                       /* 0x006814 */
    r->d[0] = d0; r->d[1] = 0x00120000u; r->d[2] = d2; r->a[4] = a4;
    push_long(m, r, 0x00006824u);
    if (Kk_007A12(m, r) < 0)
        return -1;
    d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2];
    if (d2 != 0u)
        wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d2);                    /* 0x006826 */

    w = (uint16_t)(rd16(m, a4 + 2u) + rd16(m, a2 + 0x16u));         /* 0x00682A */
    d0 = (d0 & 0xFFFF0000u) | w;
    wr16(m, a2 + 0x18u, w);

    push_long(m, r, r->d[7]);                                       /* 0x006836 */
    a3 = rd32(m, a2 + 0xAAu);
    r->d[7] = 3u;
    if (rd16(m, rd32(m, a2 + 0x6Cu) + 0x1Au) == 0u ||
        (rd8(m, a5 + 0x13A9u) & 1u) == 0u) {                        /* 0x00684A */
        do {
            w = rd16(m, a3);                                        /* 0x006852 */
            d0 = (d0 & 0xFFFF0000u) | w;
            if (w != 0u) {
                r->d[0] = d0;
                r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, a3 + 2u) + rd16(m, a2 + 4u));
                r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, a3 + 4u) + rd16(m, a2 + 8u));
                r->d[4] = rd16(m, a3 + 6u);
                r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a3 + 8u);
                r->a[3] = a3;
                push_long(m, r, 0x00006874u);                       /* 0x006870 */
                if (Kk_003E34(m, r) < 0)
                    return -1;
                d0 = r->d[0];
            }
            a3 += 0x0Au;
            r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(r->d[7] - 1u);
        } while ((uint16_t)r->d[7] != 0xFFFFu);
    }
    r->d[7] = rd32(m, r->a[7]);                                     /* 0x00687E */
    r->a[7] += 4u;

    r->d[0] = (d0 & 0xFFFF0000u) | rd16(m, a2 + 0x18u);             /* 0x006882 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, a2 + 4u) + r->d[6]);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a2 + 8u);
    r->d[4] = rd16(m, a2 + 0x10u);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | ((rd16(m, a2 + 0x12u) | rd16(m, a2 + 0x0Cu)) ^ rd16(m, a4 + 4u));
    r->d[1] = (d1 & 0xFFFF0000u) | rd16(m, a4 + 4u);
    r->a[3] = a3;
    push_long(m, r, 0x000068A8u);                                   /* 0x0068A4 */
    if (Kk_003E34(m, r) < 0)
        return -1;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a2 + 0x56u);        /* 0x0068A8 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a2 + 0x0Cu);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a2 + 4u);
    push_long(m, r, 0x000068B8u);
    if (Kk_0075CC(m, r) < 0)
        return -1;

    if (rd8(m, a5 + 0x3C24u) == 0u && (rd8(m, a2 + 2u) & 4u) != 0u) { /* 0x0068B8 */
        uint32_t opp = rd32(m, a2 + 0x6Cu);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, opp + 0x56u);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, opp + 0x0Cu);
        r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a2 + 0xAEu);
        push_long(m, r, 0x000068DEu);
        if (Kk_0075CC(m, r) < 0)
            return -1;
    }

    if ((rd8(m, a2) & 4u) == 0u) {                                  /* 0x0068DE */
        r->a[0] = a4;
        push_long(m, r, 0x000068EEu);
        hit_017DF4(m, r);
    }
    if ((rd8(m, a2) & 0x20u) != 0u) {                               /* 0x0068EE */
        r->a[0] = a4;
        push_long(m, r, 0x000068FEu);
        atk_017DF4(m, r);
    }
    wr8(m, a5 + 0x3C24u, 0xFFu);                                    /* 0x0068FE */
    push_word(m, r, 0x0001u);                                       /* 0x006902 */
    push_long(m, r, 0x0000690Au);                                   /* 0x006906 jsr $a86.w */
    r->pc = 0x000A86u;
    return 1;
}

static void mirror_017DF4(const f3mem_t *m, uint32_t a2)
{
    if (rd8(m, a2 + 0x0Cu) & 1u) {                                  /* btst.b #0,$c(a2) */
        wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));              /* neg.l $34(a2) */
        wr32(m, a2 + 0x38u, 0u - rd32(m, a2 + 0x38u));              /* neg.l $38(a2) */
    }
}

int Kk_017DF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    int t;

    if (r->pc != 0x017DF4u)
        return -1;

    r->d[3] = 0xFFFFFFF0u;                                          /* 0x017DF4 moveq #$f0,d3 */
    while (rd8(m, r->a[4] + 6u) == 0u) {                            /* 0x017DF6, 0x017DFA */
        push_long(m, r, r->d[6]);                                   /* 0x017DFC movem.l d5-d6,-(a7) */
        push_long(m, r, r->d[5]);
        t = tick_017DF4(m, r, 0x00017E04u);                         /* 0x017E00 */
        if (t) return t < 0 ? -1 : 0;
        r->d[5] = rd32(m, r->a[7]); r->a[7] += 4u;                  /* 0x017E04 */
        r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;
    }

    wr32(m, a2 + 0x34u, r->d[5]);                                   /* 0x017E0A */
    wr32(m, a2 + 0x38u, r->d[6]);                                   /* 0x017E0E */
    wr32(m, a2 + 0x3Cu, r->d[7]);                                   /* 0x017E12 */
    wr32(m, a2 + 0x40u, 0xFFFFB000u);                               /* 0x017E16 */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                       /* 0x017E1E */
    wr16(m, a2 + 0xA8u, 0x0030u);                                   /* 0x017E24 */
    mirror_017DF4(m, a2);                                           /* 0x017E2A..0x017E36 */

    while ((int16_t)rd16(m, a2 + 0x3Cu) >= 0) {                     /* 0x017E3A, 0x017E3E */
        if ((int16_t)rd16(m, a2 + 0x5Au) >= 0x59 &&                 /* 0x017E40, 0x017E46 */
            rd16(m, a2 + 0x62u) == 0x0016u) {                       /* 0x017E48, 0x017E4E */
            push_long(m, r, r->d[0]);                               /* 0x017E50 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x00ADu;            /* 0x017E54 */
            push_long(m, r, 0x00017E5Eu);                           /* 0x017E58 jsr $7c16.l */
            if (Kk_007C16(m, r) < 0) return -1;
            r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;              /* 0x017E5E */
        }
        t = tick_017DF4(m, r, 0x00017E66u);                         /* 0x017E62 */
        if (t) return t < 0 ? -1 : 0;
    }

    wr32(m, a2 + 0x34u, 0u);                                        /* 0x017E68 */
    wr32(m, a2 + 0x38u, 0u);                                        /* 0x017E6C */
    wr32(m, a2 + 0x3Cu, 0u);                                        /* 0x017E70 */
    wr32(m, a2 + 0x40u, 0xFFFFA000u);                               /* 0x017E74 */
    if ((int16_t)rd16(m, a2 + 0x5Au) < 0x59) {                      /* 0x017E7C, 0x017E82 */
        wr32(m, a2 + 0x34u, 0xFFFE0000u);                           /* 0x017E84 */
        wr32(m, a2 + 0x38u, 0x00001000u);                           /* 0x017E8C */
        mirror_017DF4(m, a2);                                       /* 0x017E94..0x017EA0 */
    }
    while ((int32_t)rd32(m, a2 + 8u) > 0) {                         /* 0x017EA4, 0x017EA8 */
        t = tick_017DF4(m, r, 0x00017EAEu);                         /* 0x017EAA */
        if (t) return t < 0 ? -1 : 0;
    }
    wr16(m, a2 + 0x5Cu, 0u);                                        /* 0x017EB0 */
    r->pc = 0x005A74u;                                              /* 0x017EB4 jmp $5a74.w */
    return 0;
}
