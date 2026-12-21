/* ROM 0x00D432: stop the fighter, select the next animation by direction and spawn effect 0x26 every eighth frame. */
#include "kk_auto.h"

/* ROM 0x0066DE: advance the animation to the frame wait or end of script.
 * Return 1 on a script terminator (rts), 0 on yield, -1 on failure. */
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
        if (w == 2u) {                                           /* 0x0066EE..0x0066F2 */
            r->d[0] = 0u;                                        /* 0x006700 */
            a4 = rd32(m, a4 + 2u);                               /* 0x006702 */
        } else if ((int16_t)w > 2) {                             /* 0x0066F4 */
            r->d[0] = set_word(r->d[0], 0x01F4u);                /* 0x006714 */
            r->d[2] = rd32(m, a4 - 4u);                          /* 0x006718 */
            a4 -= r->d[2] != 0u ? 0x1Au : 0x10u;                 /* 0x00671C..0x00671E, 0x006730 */
        } else {
            wr16(m, a2 + 0x5Eu, 0xFFFFu);                        /* 0x0066F6..0x0066FC */
            r->a[4] = a4;
            r->a[3] = rd32(m, a2 + 0xAAu);                       /* 0x0069D0 */
            if (!rd8(m, a5 - 0x1E92u))                           /* 0x0069D4..0x0069D8 */
                wr16(m, r->a[3], 0u);                            /* 0x0069DA */
            wr16(m, r->a[3] + 0x0Au, 0u);                        /* 0x0069DC */
            wr16(m, r->a[3] + 0x14u, 0u);                        /* 0x0069E0 */
            wr16(m, r->a[3] + 0x1Eu, 0u);                        /* 0x0069E4 */
            r->a[7] += 4u;                                       /* 0x0069E8 rts */
            return 1;
        }
        if (rd8(m, a4 + 0x10u) & 4u)                             /* 0x006706..0x006712, 0x006722..0x006740 */
            wr16(m, a2 + 0x54u, 0u);
        goto L_66E4;
    }
    if ((int16_t)r->d[0] > (int16_t)r->d[1]) {                   /* 0x006742..0x006744 */
        r->d[2] = rd32(m, a4 + 0x0Cu);                           /* 0x006746 */
        if (r->d[2] != 0u) {                                     /* 0x00674A */
            a4 += 0x1Au;                                         /* 0x00674C..0x006752 */
            if ((int16_t)rd16(m, a4) < 0) goto L_66E8;
        } else {
            a4 += 0x10u;                                         /* 0x006762..0x006768 */
            if ((int16_t)rd16(m, a4) < 0) goto L_66E8;
            r->d[2] = rd32(m, a4 + 0x0Cu);                       /* 0x00676C..0x006770 */
            if (r->d[2] == 0u) goto L_66E8;
        }
        if (rd8(m, a4 + 0x10u) & 4u)                             /* 0x006754..0x006760, 0x006774..0x006782 */
            wr16(m, a2 + 0x54u, 0u);
        goto L_66E8;
    }

    wr8(m, a2, rd8(m, a4 + 7u));                                 /* 0x006786 */
    if (rd16(m, a2 + 0x64u) == 0u) {                             /* 0x00678C..0x006790 */
        r->d[2] = rd32(m, a2 + 0x7Cu);                           /* 0x006794..0x006798 */
        if (r->d[2] != 0u) {
            wr32(m, a2 + 4u, rd32(m, a2 + 4u) + r->d[2]);        /* 0x00679A */
            r->d[1] = r->d[2] + rd32(m, a2 + 0x80u);             /* 0x00679E..0x0067A0 */
            r->d[2] ^= r->d[1];                                  /* 0x0067A4..0x0067A6 */
            if ((int32_t)r->d[2] < 0) {
                r->d[1] = 0u;                                    /* 0x0067A8..0x0067AA */
                wr32(m, a2 + 0x80u, 0u);
            }
            wr32(m, a2 + 0x7Cu, r->d[1]);                        /* 0x0067AE..0x0067B8 */
            wr8(m, a2 + 1u, rd8(m, a2 + 1u) & 0xFCu);            /* 0x0067B2 */
            r->d[1] = 0x00120000u;
            r->a[4] = a4;
            push_long(m, r, 0x0067C2u);                          /* 0x0067BE */
            if (Kk_007A12(m, r) < 0) return -1;
            if ((r->sr & 4u) == 0u) {                            /* 0x0067C2 */
                wr32(m, a2 + 4u, rd32(m, a2 + 4u) + r->d[2]);    /* 0x0067C4 */
                if ((rd8(m, a2 + 1u) & 0x10u) == 0u) {           /* 0x0067C8..0x0067DC */
                    uint32_t opp = rd32(m, a2 + 0x6Cu);
                    w = (uint16_t)(((rd8(m, opp + 1u) | rd8(m, a2 + 1u)) & 3u) - 3u);
                    r->d[0] = set_word(r->d[0], w);              /* 0x0067E0 */
                    if (w != 0u)
                        wr32(m, opp + 4u, rd32(m, opp + 4u) + r->d[2]);/* 0x0067E4 */
                }
            }
        }
        r->d[1] = rd32(m, a2 + 0x34u);                           /* 0x0067EC..0x0067F0 */
        wr32(m, a2 + 4u, rd32(m, a2 + 4u) + r->d[1]);
        r->d[1] = rd32(m, a2 + 0x38u);                           /* 0x0067F4..0x0067F8 */
        wr32(m, a2 + 0x34u, rd32(m, a2 + 0x34u) + r->d[1]);
        r->d[1] = rd32(m, a2 + 0x3Cu);                           /* 0x0067FC */
        wr32(m, a2 + 8u, rd32(m, a2 + 8u) + r->d[1]);            /* 0x006800..0x006804 */
        if ((int32_t)rd32(m, a2 + 8u) < 0)
            wr32(m, a2 + 8u, 0u);                                /* 0x006806 */
    }
    r->d[1] = rd32(m, a2 + 0x40u);                               /* 0x00680A..0x00680E */
    wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x3Cu) + r->d[1]);
    r->d[6] = 0u;                                                /* 0x006812 */

    wr8(m, a2 + 1u, rd8(m, a2 + 1u) & 0xFCu);                    /* 0x006814..0x00681A */
    r->d[1] = 0x00120000u;
    r->a[4] = a4;
    push_long(m, r, 0x006824u);                                  /* 0x006820 */
    if (Kk_007A12(m, r) < 0) return -1;
    if ((r->sr & 4u) == 0u)                                      /* 0x006824 */
        wr32(m, a2 + 4u, rd32(m, a2 + 4u) + r->d[2]);            /* 0x006826 */
    w = (uint16_t)(rd16(m, a4 + 2u) + rd16(m, a2 + 0x16u));      /* 0x00682A..0x00682E */
    r->d[0] = set_word(r->d[0], w);
    wr16(m, a2 + 0x18u, w);                                      /* 0x006832 */

    push_long(m, r, r->d[7]);                                    /* 0x006836..0x00683E */
    a3 = rd32(m, a2 + 0xAAu);                                    /* 0x00683A */
    r->d[7] = 3u;
    if (rd16(m, rd32(m, a2 + 0x6Cu) + 0x1Au) != 0u &&            /* 0x006840..0x006850 */
        (rd8(m, a5 + 0x13A9u) & 1u) != 0u) {
        a3 += 0x0Au;                                             /* 0x006874 */
        r->d[7] = 2u;
    }
    for (;;) {
        w = rd16(m, a3);                                         /* 0x006852..0x00686C */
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
        a3 += 0x0Au;                                             /* 0x006874 */
        r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));   /* 0x00687A dbra */
        if ((uint16_t)r->d[7] == 0xFFFFu) break;
    }
    r->d[7] = rd32(m, r->a[7]);                                  /* 0x00687E */
    r->a[7] += 4u;

    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x18u));            /* 0x006882 */
    r->d[2] = set_word(r->d[2], rd16(m, a2 + 4u) + r->d[6]);     /* 0x006886..0x00688A */
    r->d[3] = set_word(r->d[3], rd16(m, a2 + 8u));               /* 0x00688C */
    r->d[4] = rd16(m, a2 + 0x10u);                               /* 0x006890..0x006892 */
    r->d[5] = set_word(r->d[5], (rd16(m, a2 + 0x12u) | rd16(m, a2 + 0x0Cu)) ^ rd16(m, a4 + 4u));
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 4u));
    r->a[3] = a3;
    push_long(m, r, 0x0068A8u);                                  /* 0x006896..0x0068A4 */
    if (Kk_003E34(m, r) < 0) return -1;

    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x56u));            /* 0x0068A8..0x0068B0 */
    r->d[1] = set_word(r->d[1], rd16(m, a2 + 0x0Cu));
    r->d[2] = set_word(r->d[2], rd16(m, a2 + 4u));
    push_long(m, r, 0x0068B8u);                                  /* 0x0068B4 */
    if (Kk_0075CC(m, r) < 0) return -1;
    if (rd8(m, a5 + 0x3C24u) == 0u && (rd8(m, a2 + 2u) & 4u) != 0u) {/* 0x0068B8..0x0068DA */
        uint32_t opp = rd32(m, a2 + 0x6Cu);
        r->d[0] = set_word(r->d[0], rd16(m, opp + 0x56u));
        r->d[1] = set_word(r->d[1], rd16(m, opp + 0x0Cu));
        r->d[2] = set_word(r->d[2], rd16(m, a2 + 0xAEu));
        push_long(m, r, 0x0068DEu);
        if (Kk_0075CC(m, r) < 0) return -1;
    }
    if (!(rd8(m, a2) & 4u)) {                                    /* 0x0068DE..0x0068E4 */
        r->a[0] = a4;                                            /* 0x0068E6 */
        push_long(m, r, 0x0068EEu);                              /* 0x0068E8 */
        if (Kk_03C558(m, r) < 0) return -1;
    }
    if (rd8(m, a2) & 0x20u) {                                    /* 0x0068EE..0x0068F4 */
        r->a[0] = a4;                                            /* 0x0068F6 */
        push_long(m, r, 0x0068FEu);                              /* 0x0068F8 */
        if (Kk_03C5DE(m, r) < 0) return -1;
    }
    wr8(m, a5 + 0x3C24u, 0xFFu);                                 /* 0x0068FE */

    push_word(m, r, 1u);                                         /* 0x006902 */
    push_long(m, r, 0x00690Au);                                  /* 0x006906 */
    r->pc = 0x000A86u;
    return 0;
}

int Kk_00D432(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];
    uint16_t index;
    int step;

    switch (r->pc) {
    case 0x00D432u: goto L_D432;
    case 0x00D472u: goto L_D472;                                 /* return from the animation task */
    default: return -1;
    }

L_D432:
    wr8(m, a2 + 3u, rd8(m, a2 + 3u) & 0x7Fu);                    /* 0x00D432 */
    wr32(m, a2 + 8u, 0u);                                        /* 0x00D438 */
    wr32(m, a2 + 0x34u, 0u);                                     /* 0x00D43C */
    wr32(m, a2 + 0x38u, 0u);                                     /* 0x00D440 */
    wr32(m, a2 + 0x3Cu, 0u);                                     /* 0x00D444 */
    wr32(m, a2 + 0x40u, 0u);                                     /* 0x00D448 */
    wr16(m, a2 + 0x62u, 0u);                                     /* 0x00D44C */
    wr16(m, a2 + 0x9Eu, 0u);                                     /* 0x00D450 */
    wr16(m, a2 + 0xB6u, 0u);                                     /* 0x00D454 */

    for (;;) {
        if (rd16(m, a2 + 0x5Eu)) {                               /* 0x00D458..0x00D45C */
L_D45E:
            wr16(m, a2 + 0x5Eu, 0u);                             /* 0x00D45E */
            wr16(m, a2 + 0xA6u, 20u);                            /* 0x00D462 */
            r->a[0] = rd32(m, a2 + 0x78u);                       /* 0x00D468 */
            r->pc = 0x00D46Cu;                                   /* 0x00D46C jmp (a0) */
            return 0;
        }
        push_long(m, r, 0x00D472u);                              /* 0x00D46E */
        step = advance_to_yield(m, r);
        if (step <= 0) return step;

L_D472:
        if (rd8(m, r->a[4] + 6u)) {                              /* 0x00D472..0x00D476 */
            if (rd8(m, a2 + 2u) & 0x80u) {                       /* 0x00D478..0x00D47E */
                push_long(m, r, 0x00D486u);                      /* 0x00D480 */
                if (Kk_02AE04(m, r) < 0) return -1;
                if ((uint16_t)r->d[0]) goto L_D45E;              /* 0x00D486 bne */
            }
            push_long(m, r, 0x00D48Cu);                          /* 0x00D488 */
            if (Kk_006A32(m, r) < 0) return -1;
            if (rd8(m, a2 + 1u) & 0x20u) {                       /* 0x00D48C..0x00D492 */
                wr8(m, a2 + 1u, rd8(m, a2 + 1u) & 0xDFu);        /* 0x00D494 */
                wr16(m, a2 + 0xA6u, 0u);                         /* 0x00D49A */
                r->a[0] = rd32(m, a2 + 0x78u);                   /* 0x00D49E */
                r->pc = 0x00D4A2u;                               /* 0x00D4A2 jmp (a0) */
                return 0;
            }
        }

        index = (uint16_t)(rd16(m, a2 + 0x1Au) - 1u);            /* 0x00D4A4..0x00D4A8 */
        if (rd8(m, a2 + 0x67u) & 2u)                             /* 0x00D4AA..0x00D4B0 */
            index = (uint16_t)(index - 4u);                      /* 0x00D4B2 */
        r->a[4] = rd32(m, a2 + 0x28u);                           /* 0x00D4B4 */
        r->a[4] = rd32(m, r->a[4] + 4u * (uint32_t)(int16_t)index);/* 0x00D4B8 */
        r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x62u) & 7u);   /* 0x00D4BC..0x00D4C0 */
        if ((uint16_t)r->d[0]) continue;                         /* 0x00D4C4 */
        r->d[0] = set_word(r->d[0], rd16(m, a2 + 4u));           /* 0x00D4C6 */
        push_long(m, r, r->d[0]);                                /* 0x00D4CA */
        push_word(m, r, 0x26u);                                  /* 0x00D4CC */
        push_long(m, r, 0x00D4D4u);                              /* 0x00D4D0 */
        if (Kk_000CC4(m, r) < 0) return -1;
        r->a[7] += 6u;                                           /* 0x00D4D4..0x00D4D6 */
    }
}
