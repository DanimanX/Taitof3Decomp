/* ROM 0x01708C: hit reaction: play the voice, pick the animation (grounded or airborne) and run it to the first frame wait. */
#include "kk_auto.h"

/* 0x03C558: record the active hitbox entry into the A5+0x40F8 list. */
static void hitbox_add(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a2 = r->a[2], a5 = r->a[5];
    uint32_t d0 = set_word(r->d[0], 1u), d1, a1;                 /* 0x03C558 */
    uint16_t d2, d3;

    if (rd8(m, a2 + 1u) & 0x40u)
        d0 = set_word(d0, 2u);                                   /* 0x03C564 */
    r->d[0] = d0;
    d1 = rd32(m, a0 + 8u);                                       /* 0x03C568 */
    r->d[1] = d1;
    if (d1 == 0u) {
        r->a[7] += 4u;
        return;
    }
    push_word(m, r, (uint16_t)r->d[3]);                          /* 0x03C56E */
    push_word(m, r, (uint16_t)r->d[2]);
    d2 = rd16(m, a2 + 4u);
    d3 = rd16(m, a2 + 8u);
    a0 = d1;
    a1 = rd32(m, a5 + 0x40F8u);                                  /* 0x03C57C */
    wr16(m, a1, (uint16_t)d0);
    wr32(m, a1 + 2u, a2);
    a1 += 6u;
    d1 = set_word(d1, rd16(m, a0));
    a0 += 2u;
    wr16(m, a1, (uint16_t)d1);                                   /* 0x03C58C */
    a1 += 2u;
    if (rd8(m, a2 + 0x0Cu) & 1u) {                               /* 0x03C58E */
        do {
            wr32(m, a1, rd32(m, a0)); a0 += 4u; a1 += 4u;
            wr16(m, a1 - 4u, (uint16_t)(rd16(m, a1 - 4u) + d2));
            wr32(m, a1, rd32(m, a0)); a0 += 4u; a1 += 4u;
            wr16(m, a1 - 4u, (uint16_t)(rd16(m, a1 - 4u) + d3));
            d1 = set_word(d1, (uint16_t)(d1 - 1u));
        } while ((uint16_t)d1 != 0xFFFFu);
    } else {
        do {
            uint16_t w = (uint16_t)(0u - rd16(m, a0));           /* 0x03C5A8 */
            a0 += 2u;
            w = (uint16_t)(w - rd16(m, a0) + d2);
            d0 = set_word(d0, w);
            d0 = (d0 << 16) | (d0 >> 16);                        /* 0x03C5B0 */
            d0 = set_word(d0, rd16(m, a0));
            a0 += 2u;
            wr32(m, a1, d0); a1 += 4u;
            wr32(m, a1, rd32(m, a0)); a0 += 4u; a1 += 4u;
            wr16(m, a1 - 4u, (uint16_t)(rd16(m, a1 - 4u) + d3));
            d1 = set_word(d1, (uint16_t)(d1 - 1u));
        } while ((uint16_t)d1 != 0xFFFFu);
    }
    wr32(m, a5 + 0x40F8u, a1);                                   /* 0x03C5C0 */
    wr8(m, a1, 0xFFu);
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7]));               /* 0x03C5C6 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[7] + 2u));
    r->a[7] += 8u;
}

/* 0x03C5DE: record the active attackbox entry into the A5+0x42FC list. */
static void attackbox_add(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a2 = r->a[2], a5 = r->a[5];
    uint16_t d0 = 2u;                                            /* 0x03C5DE */
    uint32_t d1, a1, saved_a1;

    if (rd8(m, a2 + 1u) & 0x40u)
        d0 = 1u;
    d1 = set_word(r->d[1], rd16(m, a2 + 0x54u));                 /* 0x03C5EE */
    d0 ^= (uint16_t)d1;
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = d1;
    if (d0 == 0u) {
        r->a[7] += 4u;
        return;
    }
    d1 = rd32(m, a0 + 0x0Cu);                                    /* 0x03C5F6 */
    r->d[1] = d1;
    if (d1 == 0u) {
        r->a[7] += 4u;
        return;
    }
    d1 = 0u;
    a1 = rd32(m, a5 + 0x42FCu);                                  /* 0x03C5FE */
    push_long(m, r, a1);
    saved_a1 = a1;
    if (rd8(m, a0 + 0x12u) & 0x40u) {                            /* 0x03C604 */
        uint32_t a3;
        push_long(m, r, r->a[3]);
        a3 = a5 + 0x42F4u;
        d1 = 0xFFFF0000u | (uint16_t)(0xFFFFu - rd16(m, a2 + 0x62u));
        for (;;) {
            a3 += 0x0Cu;                                         /* 0x03C618 */
            if (a1 == a3)
                break;
            if ((uint16_t)d1 <= rd16(m, a3 + 2u))
                continue;
            while (a1 != a3) {                                   /* 0x03C626 */
                a1 -= 4u; wr32(m, a1 + 12u, rd32(m, a1));
                a1 -= 4u; wr32(m, a1 + 12u, rd32(m, a1));
                a1 -= 4u; wr32(m, a1 + 12u, rd32(m, a1));
            }
            break;
        }
        r->a[3] = rd32(m, r->a[7]);                              /* 0x03C636 */
        r->a[7] += 4u;
    }
    wr16(m, a1, d0);                                             /* 0x03C638 */
    wr16(m, a1 + 2u, (uint16_t)d1);
    wr32(m, a1 + 4u, a2);
    wr32(m, a1 + 8u, a0);
    a1 = saved_a1 + 0x0Cu;                                       /* 0x03C646 */
    r->a[7] += 4u;
    wr32(m, a5 + 0x42FCu, a1);
    wr8(m, a1, 0xFFu);
    r->d[1] = d1;
    r->a[1] = a1;
    r->a[7] += 4u;
}

/* 0x0066DE: advance the fighter animation script (A4) up to the frame wait at
 * 0x006906. Returns 0 on yield, -1 on a path not translated here. */
static int advance_to_yield(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2], a5 = r->a[5];
    uint32_t a4 = r->a[4], a3;
    uint16_t w, frame;

    frame = (uint16_t)(rd16(m, a2 + 0x62u) + 1u);                /* 0x0066DE, 0x0066E2 */
    r->d[0] = set_word(r->d[0], frame);
L_66E4:
    wr16(m, a2 + 0x62u, (uint16_t)r->d[0]);                      /* 0x0066E4 */
L_66E8:
    r->d[1] = set_word(r->d[1], rd16(m, a4));                    /* 0x0066E8 */
    if ((int16_t)r->d[1] < 0) {                                  /* 0x0066EA */
        w = (uint16_t)(0u - r->d[1]);                            /* 0x0066EC */
        r->d[1] = set_word(r->d[1], w);
        if (w == 2u) {                                           /* 0x0066EE */
            r->d[0] = 0u;                                        /* 0x006700 */
            a4 = rd32(m, a4 + 2u);                               /* 0x006702 */
        } else if ((int16_t)w > 2) {                             /* 0x0066F4 */
            r->d[0] = set_word(r->d[0], 0x01F4u);                /* 0x006714 */
            r->d[2] = rd32(m, a4 - 4u);                          /* 0x006718 */
            a4 -= r->d[2] != 0u ? 0x1Au : 0x10u;                 /* 0x00671E, 0x006730 */
        } else {
            return -1;     /* 0x0066F6 end of script (no capture reaches it yet) */
        }
        if (rd8(m, a4 + 0x10u) & 4u)                             /* 0x006706 */
            wr16(m, a2 + 0x54u, 0u);
        goto L_66E4;
    }
    if ((int16_t)r->d[0] > (int16_t)r->d[1]) {                   /* 0x006742 */
        r->d[2] = rd32(m, a4 + 0x0Cu);                           /* 0x006746 */
        if (r->d[2] != 0u) {                                     /* 0x00674A */
            a4 += 0x1Au;                                         /* 0x00674C */
            if ((int16_t)rd16(m, a4) < 0) goto L_66E8;
        } else {
            a4 += 0x10u;                                         /* 0x006762 */
            if ((int16_t)rd16(m, a4) < 0) goto L_66E8;
            r->d[2] = rd32(m, a4 + 0x0Cu);                       /* 0x00676C */
            if (r->d[2] == 0u) goto L_66E8;
        }
        if (rd8(m, a4 + 0x10u) & 4u)
            wr16(m, a2 + 0x54u, 0u);
        goto L_66E8;
    }

    wr8(m, a2, rd8(m, a4 + 7u));                                 /* 0x006786 */
    if (rd16(m, a2 + 0x64u) == 0u) {                             /* 0x00678C */
        r->d[2] = rd32(m, a2 + 0x7Cu);                           /* 0x006794 */
        if (r->d[2] != 0u) {
            wr32(m, a2 + 4u, rd32(m, a2 + 4u) + r->d[2]);        /* 0x00679A */
            r->d[1] = r->d[2] + rd32(m, a2 + 0x80u);             /* 0x00679E */
            r->d[2] ^= r->d[1];                                  /* 0x0067A4 */
            if ((int32_t)r->d[2] < 0) {
                r->d[1] = 0u;                                    /* 0x0067A8 */
                wr32(m, a2 + 0x80u, 0u);
            }
            wr32(m, a2 + 0x7Cu, r->d[1]);                        /* 0x0067AE */
            wr8(m, a2 + 1u, rd8(m, a2 + 1u) & 0xFCu);            /* 0x0067B2 */
            r->d[1] = 0x00120000u;
            r->a[4] = a4;
            push_long(m, r, 0x0067C2u);                          /* 0x0067BE */
            if (Kk_007A12(m, r) < 0) return -1;
            if ((r->sr & 4u) == 0u) {                            /* 0x0067C2 */
                wr32(m, a2 + 4u, rd32(m, a2 + 4u) + r->d[2]);    /* 0x0067C4 */
                if ((rd8(m, a2 + 1u) & 0x10u) == 0u) {           /* 0x0067C8 */
                    uint32_t opp = rd32(m, a2 + 0x6Cu);
                    w = (uint16_t)(((rd8(m, opp + 1u) | rd8(m, a2 + 1u)) & 3u) - 3u);
                    r->d[0] = set_word(r->d[0], w);              /* 0x0067E0 */
                    if (w != 0u)
                        wr32(m, opp + 4u, rd32(m, opp + 4u) + r->d[2]); /* 0x0067E4 */
                }
            }
        }
        r->d[1] = rd32(m, a2 + 0x34u);                           /* 0x0067EC */
        wr32(m, a2 + 4u, rd32(m, a2 + 4u) + r->d[1]);
        r->d[1] = rd32(m, a2 + 0x38u);                           /* 0x0067F4 */
        wr32(m, a2 + 0x34u, rd32(m, a2 + 0x34u) + r->d[1]);
        r->d[1] = rd32(m, a2 + 0x3Cu);                           /* 0x0067FC */
        wr32(m, a2 + 8u, rd32(m, a2 + 8u) + r->d[1]);            /* 0x006800 */
        if ((int32_t)rd32(m, a2 + 8u) < 0)
            wr32(m, a2 + 8u, 0u);                                /* 0x006806 */
    }
    r->d[1] = rd32(m, a2 + 0x40u);                               /* 0x00680A */
    wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x3Cu) + r->d[1]);
    r->d[6] = 0u;                                                /* 0x006812 */

    wr8(m, a2 + 1u, rd8(m, a2 + 1u) & 0xFCu);                    /* 0x006814 */
    r->d[1] = 0x00120000u;
    r->a[4] = a4;
    push_long(m, r, 0x006824u);                                  /* 0x006820 */
    if (Kk_007A12(m, r) < 0) return -1;
    if ((r->sr & 4u) == 0u)
        wr32(m, a2 + 4u, rd32(m, a2 + 4u) + r->d[2]);            /* 0x006826 */
    w = (uint16_t)(rd16(m, a4 + 2u) + rd16(m, a2 + 0x16u));      /* 0x00682A */
    r->d[0] = set_word(r->d[0], w);
    wr16(m, a2 + 0x18u, w);                                      /* 0x006832 */

    push_long(m, r, r->d[7]);                                    /* 0x006836 */
    a3 = rd32(m, a2 + 0xAAu);                                    /* 0x00683A */
    r->d[7] = 3u;
    if (rd16(m, rd32(m, a2 + 0x6Cu) + 0x1Au) != 0u &&            /* 0x006840 */
        (rd8(m, a5 + 0x13A9u) & 1u) != 0u) {
        a3 += 0x0Au;                                             /* 0x006874 */
        r->d[7] = 2u;
    }
    for (;;) {
        w = rd16(m, a3);                                         /* 0x006852 */
        r->d[0] = set_word(r->d[0], w);
        if (w != 0u) {
            r->d[2] = set_word(r->d[2], rd16(m, a3 + 2u) + rd16(m, a2 + 4u));
            r->d[3] = set_word(r->d[3], rd16(m, a3 + 4u) + rd16(m, a2 + 8u));
            r->d[4] = rd16(m, a3 + 6u);
            r->d[5] = set_word(r->d[5], rd16(m, a3 + 8u));
            r->a[3] = a3;
            push_long(m, r, 0x006874u);                          /* 0x006870 */
            if (Kk_003E34(m, r) < 0) return -1;
        }
        a3 += 0x0Au;
        r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));   /* 0x00687A dbra */
        if ((uint16_t)r->d[7] == 0xFFFFu) break;
    }
    r->d[7] = rd32(m, r->a[7]);                                  /* 0x00687E */
    r->a[7] += 4u;

    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x18u));            /* 0x006882 */
    r->d[2] = set_word(r->d[2], rd16(m, a2 + 4u) + r->d[6]);     /* 0x006886 */
    r->d[3] = set_word(r->d[3], rd16(m, a2 + 8u));               /* 0x00688C */
    r->d[4] = rd16(m, a2 + 0x10u);                               /* 0x006890 */
    r->d[5] = set_word(r->d[5], (rd16(m, a2 + 0x12u) | rd16(m, a2 + 0x0Cu)) ^ rd16(m, a4 + 4u));
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 4u));
    r->a[3] = a3;
    push_long(m, r, 0x0068A8u);                                  /* 0x0068A4 */
    if (Kk_003E34(m, r) < 0) return -1;

    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x56u));            /* 0x0068A8 */
    r->d[1] = set_word(r->d[1], rd16(m, a2 + 0x0Cu));
    r->d[2] = set_word(r->d[2], rd16(m, a2 + 4u));
    push_long(m, r, 0x0068B8u);                                  /* 0x0068B4 */
    if (Kk_0075CC(m, r) < 0) return -1;
    if (rd8(m, a5 + 0x3C24u) == 0u && (rd8(m, a2 + 2u) & 4u) != 0u) { /* 0x0068B8 */
        uint32_t opp = rd32(m, a2 + 0x6Cu);
        r->d[0] = set_word(r->d[0], rd16(m, opp + 0x56u));
        r->d[1] = set_word(r->d[1], rd16(m, opp + 0x0Cu));
        r->d[2] = set_word(r->d[2], rd16(m, a2 + 0xAEu));
        push_long(m, r, 0x0068DEu);
        if (Kk_0075CC(m, r) < 0) return -1;
    }
    if ((rd8(m, a2) & 4u) == 0u) {                               /* 0x0068DE */
        r->a[0] = a4;                                            /* 0x0068E6 */
        push_long(m, r, 0x0068EEu);
        hitbox_add(m, r);
    }
    if ((rd8(m, a2) & 0x20u) != 0u) {                            /* 0x0068EE */
        r->a[0] = a4;                                            /* 0x0068F6 */
        push_long(m, r, 0x0068FEu);
        attackbox_add(m, r);
    }
    wr8(m, a5 + 0x3C24u, 0xFFu);                                 /* 0x0068FE */

    push_word(m, r, 1u);                                         /* 0x006902 */
    push_long(m, r, 0x00690Au);                                  /* 0x006906 */
    r->pc = 0x000A86u;
    return 0;
}

/* 0x005BF0 / 0x005CD6: common start of the reaction animation (A4 from 0x0066D0). */
static int reset_motion(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];
    wr32(m, a2 + 0x34u, 0u);                                     /* 0x005BF8 */
    wr32(m, a2 + 0x38u, 0u);
    wr32(m, a2 + 0x3Cu, 0u);
    wr32(m, a2 + 0x40u, 0u);
    wr16(m, a2 + 0x62u, 0u);                                     /* 0x005C08 */
    wr16(m, a2 + 0x10u, 0x000Bu);                                /* 0x005C0C */
    wr16(m, a2 + 0x54u, 0u);                                     /* 0x005C12 */
    return 0;
}

/* 0x005C4C: the reaction was interrupted, go on at the address in $78(A2) */
static int end_reaction(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];
    wr8(m, a2 + 1u, rd8(m, a2 + 1u) & 0xDFu);                    /* 0x005C4C bclr.b #$5, $1(a2) */
    wr16(m, a2 + 0x9Au, (rd8(m, a2) & 0x40u) ? 0x32u : 0u);      /* 0x005C52 clr.w $9a(a2) ; 0x005C56 btst.b #$6, $0(a2) ; 0x005C5C beq.b $5c64 ; 0x005C5E move.w #$32, $9a(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                     /* 0x005C64 clr.w $5e(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                               /* 0x005C68 movea.l $78(a2), a0 */
    r->pc = r->a[0];                                             /* 0x005C6C jmp (a0) */
    return 0;
}

int Kk_01708C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];
    const int airborne = (rd8(m, a2) & 0x80u) != 0u;             /* 0x01708C, 0x01708E */

    if (!airborne) {
        push_long(m, r, 0x016D72u);                              /* 0x016D6E */
        if (Kk_006A32(m, r) < 0) return -1;
        if (rd8(m, a2 + 1u) & 0x20u) {                           /* 0x016D72 */
            wr8(m, a2 + 1u, rd8(m, a2 + 1u) & 0xDFu);            /* 0x016D7A bclr.b #$5, $1(a2) */
            r->pc = 0x016B3Eu;                                   /* 0x016D80 bra.w $16b3e */
            return 0;
        }
    }
    push_long(m, r, r->d[0]);                                    /* 0x017092 / 0x016D84 */
    r->d[0] = set_word(r->d[0], 0x00ABu);                              /* 0x017096 / 0x016D88 move.w #$ab, d0 */
    push_long(m, r, airborne ? 0x0170A0u : 0x016D92u);                 /* 0x01709A / 0x016D8C jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                  /* 0x0170A0 / 0x016D92 */
    r->a[7] += 4u;

    if (airborne) {
        wr16(m, a2 + 0x5Au, rd32(m, a2 + 0x34u) ? 0x003Du : 0x0033u);  /* 0x0170A4..0x0170AA, 0x0170B0, 0x0170B4..0x0170BA */
        /* 0x005C9A btst #7 is set here, so bra $5cd6 */
        push_long(m, r, 0x005CDAu);                              /* 0x005CD6 */
        if (Kk_0066D0(m, r) < 0) return -1;
        wr8(m, a2 + 3u, rd8(m, a2 + 3u) & 0xFBu);                /* 0x005CDA */
        wr16(m, a2 + 0x62u, 0u);                                 /* 0x005CE0 */
        wr16(m, a2 + 0x10u, 0x000Bu);                            /* 0x005CE4 */
        wr16(m, a2 + 0x54u, 0u);                                 /* 0x005CEA */
        push_long(m, r, 0x005D0Au);                              /* 0x005D06 */
        return advance_to_yield(m, r);
    }

    push_long(m, r, 0x016D9Au);                                  /* 0x016D96 */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x016D9Eu);                                  /* 0x016D9A */
    if (Kk_007722(m, r) < 0) return -1;
    wr16(m, a2 + 0x5Au, (int16_t)r->d[0] <= 0x46 ? 0x0015u : 0x001Fu); /* 0x016D9E..0x016DAE */

    push_long(m, r, 0x005BF4u);                                  /* 0x005BF0 */
    if (Kk_0066D0(m, r) < 0) return -1;
    push_long(m, r, 0x005BF8u);                                  /* 0x005BF4 */
    if (Kk_0076F0(m, r) < 0) return -1;
    reset_motion(m, r);
    r->d[7] = rd32(m, a2 + 0x66u) & 0x70700707u;                 /* 0x005C16, 0x005C1A */
    if (rd16(m, a2 + 0x5Eu) != 0u)                               /* 0x005C20 */
        return end_reaction(m, r);
    if ((uint16_t)r->d[6] == 0u &&                               /* 0x005C26 */
        rd32(m, r->a[4] + 0x0Cu) == 0u &&                        /* 0x005C2A */
        (int16_t)rd16(m, a2 + 0x62u) < 2) {                      /* 0x005C30 */
        push_long(m, r, r->d[7]);                                /* 0x005C38 */
        push_long(m, r, 0x005C40u);                              /* 0x005C3C */
        if (Kk_006A32(m, r) < 0) return -1;
        r->d[7] = rd32(m, r->a[7]);                              /* 0x005C40 */
        r->a[7] += 4u;
        if (rd8(m, a2 + 1u) & 0x20u)                             /* 0x005C44 */
            return end_reaction(m, r);
    }
    push_long(m, r, 0x005C72u);                                  /* 0x005C6E */
    return advance_to_yield(m, r);
}
