/* ROM 0x00D4D8: task tail that releases the grabbed opponent, stops the fighter and plays its animation to the end. */
#include "kk_auto.h"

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
    if ((rd8(m, a2) & 4u) == 0u)                                 /* 0x0068DE */
        return -1;         /* 0x0068E6 jsr $3c558 (hitbox list, not translated here) */
    if ((rd8(m, a2) & 0x20u) != 0u)                              /* 0x0068EE */
        return -1;         /* 0x0068F6 jsr $3c5de (attackbox list, not translated here) */
    wr8(m, a5 + 0x3C24u, 0xFFu);                                 /* 0x0068FE */

    push_word(m, r, 1u);                                         /* 0x006902 */
    push_long(m, r, 0x00690Au);                                  /* 0x006906 */
    r->pc = 0x000A86u;
    return 0;
}

int Kk_00D4D8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2], a5 = r->a[5];

    wr8(m, a5 + 0x139Au, 1u);                                    /* 0x00D4D8 */
    wr16(m, a2 + 0x1Au, 0u);                                     /* 0x00D4DE */
    wr16(m, a5 + 0x6166u, 4u);                                   /* 0x00D4E2 */
    if (rd16(m, a2 + 0x56u) == 6u &&                             /* 0x00D4E8 */
        rd8(m, rd32(m, a2 + 0x6Cu) + 0xE4u) != 0u &&             /* 0x00D4F0 */
        (int16_t)rd16(m, rd32(m, a2 + 0x6Cu) + 0x60u) >= 0) {    /* 0x00D4FA */
        r->a[3] = rd32(m, a2 + 0x2Cu);                           /* 0x00D504 */
        wr32(m, r->a[3] + 0x2Cu, a2);                            /* 0x00D508 */
        wr16(m, r->a[3] + 0x56u, 1u);                            /* 0x00D50C */
        push_long(m, r, r->a[3]);                                /* 0x00D512 */
        push_word(m, r, 0x006Au);                                /* 0x00D514 */
        push_long(m, r, 0x00D51Cu);                              /* 0x00D518 */
        if (Kk_000CC4(m, r) < 0) return -1;
        r->a[7] += 6u;                                           /* 0x00D51C */
    }
    wr32(m, a2 + 0x08u, 0u);                                     /* 0x00D51E */
    wr32(m, a2 + 0x34u, 0u);
    wr32(m, a2 + 0x38u, 0u);
    wr32(m, a2 + 0x3Cu, 0u);
    wr32(m, a2 + 0x40u, 0u);
    wr16(m, a2 + 0x62u, 0u);                                     /* 0x00D532 */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x22u));                    /* 0x00D536 */
    wr16(m, a2 + 0xA8u, 0u);                                     /* 0x00D53C */

    if (rd16(m, a2 + 0x5Eu) != 0u)                               /* 0x00D540 */
        return -1;         /* 0x00D54C..0x00D554 bra $cd80 (no capture reaches it yet) */
    push_long(m, r, 0x00D54Au);                                  /* 0x00D546 jsr $66de.w */
    return advance_to_yield(m, r);
}
