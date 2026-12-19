/* ROM 0x018000: play the paired attack animation and transfer to the landing state. */
#include "kk_auto.h"

/* ROM 0x000C34: replace the opponent's task by ID, then allocate its slot. */
static int replace_task(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, rd16(m, r->a[7] + 4u));   /* 0x000C34 */
    push_long(m, r, 0x000C3Cu);              /* 0x000C38 */
    if (Kk_000B56(m, r) != 0)
        return -1;
    r->a[7] += 2u;                          /* 0x000C3C */
    return Kk_000C3E(m, r);                  /* 0x000C3E */
}

int Kk_018000(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a3 = r->a[3];
    wr8(m, a2 + 3u, rd8(m, a2 + 3u) & ~4u);             /* 0x018000 */
    wr32(m, a3 + 4u, rd32(m, a2 + 4u));                 /* 0x018006 */
    wr32(m, a2 + 8u, rd32(m, a2 + 8u) + 0x20000u);      /* 0x01800C */
    wr32(m, a2 + 0x34u, 0u);                           /* 0x018014 */
    wr32(m, a2 + 0x38u, 0u);                           /* 0x018018 */
    wr32(m, a2 + 0x3Cu, 0u);                           /* 0x01801C */
    wr32(m, a2 + 0x40u, 0u);                           /* 0x018020 */
    wr16(m, a2 + 0x62u, 0u);                           /* 0x018024 */
    wr16(m, a2 + 0x10u, 0xBu);                         /* 0x018028 */
    wr16(m, a3 + 0x10u, 0xAu);                         /* 0x01802E */
    wr16(m, a2 + 0x1Eu, 0u);                           /* 0x018034 */
    wr16(m, a3 + 0xCu, rd16(m, a2 + 0xCu) ^ 0x100u);    /* 0x018038, 0x01803E */
    r->d[6] = 0u;                                      /* 0x018044 */
    r->d[7] = 0u;                                      /* 0x018046 */

    for (;;) {
        if (!rd8(m, r->a[4] + 6u))                    /* 0x018048, 0x01804C */
            wr8(m, a2 + 3u, rd8(m, a2 + 3u) & ~1u);    /* 0x01804E */
        if (!(uint16_t)r->d[7]) {                      /* 0x018054, 0x018056 */
            if (rd8(m, r->a[4] + 6u) == 1u) {         /* 0x01805A, 0x018060 */
                uint16_t x = rd16(m, r->a[1] + 4u);    /* 0x018064 */
                if (!(rd8(m, a2 + 0xCu) & 1u))        /* 0x018068, 0x01806E */
                    x = (uint16_t)-x;                  /* 0x018070 */
                r->d[0] = set_word(r->d[0], (uint16_t)(x + rd16(m, a2 + 4u))); /* 0x018072 */
                wr16(m, a3 + 4u, (uint16_t)r->d[0]);   /* 0x018076 */
                r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a2 + 8u) + rd16(m, r->a[1] + 6u))); /* 0x01807A, 0x01807E */
                wr16(m, a3 + 8u, (uint16_t)r->d[0]);   /* 0x018082 */
                wr8(m, a2 + 2u, rd8(m, a2 + 2u) & ~4u); /* 0x018086 */
                wr8(m, a3 + 1u, rd8(m, a3 + 1u) & ~0x10u); /* 0x01808C */
                wr16(m, a3 + 0x1Au, 0x29u);           /* 0x018092 */
                wr16(m, a3 + 0x84u, rd16(m, a3 + 0xCu)); /* 0x018098 */
                r->d[0] = set_word(r->d[0], 0x32u);     /* 0x01809E */
                push_long(m, r, 0x0180A6u);            /* 0x0180A2 */
                wr16(m, a3 + 0xEAu, (uint16_t)(rd16(m, a3 + 0xEAu) + (uint16_t)r->d[0])); /* 0x007C68 */
                r->a[7] += 4u;                         /* 0x007C6C */
                r->d[0] = set_word(r->d[0], 0x3Cu);     /* 0x0180A6 */
                push_long(m, r, 0x0180AEu);            /* 0x0180AA */
                wr16(m, a3 + 0xECu, (uint16_t)(rd16(m, a3 + 0xECu) + (uint16_t)r->d[0])); /* 0x007C6E */
                r->a[7] += 4u;                         /* 0x007C72 */
                push_long(m, r, a3);                   /* 0x0180AE */
                push_word(m, r, rd16(m, a3 + 0x14u));  /* 0x0180B0 */
                push_long(m, r, 0x0180B8u);            /* 0x0180B4 */
                if (replace_task(m, r) != 0)
                    return -1;
                r->a[7] += 6u;                         /* 0x0180B8 */
                wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu)); /* 0x0180BA */
                wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u)); /* 0x0180C0 */
                r->d[7] = UINT32_MAX;                  /* 0x0180C6 */
                wr8(m, r->a[5] + 0x3C25u, 0xFFu);     /* 0x0180C8 */
                r->d[0] = set_word(r->d[0], rd16(m, a3 + 0x56u)); /* 0x0180CC */
                r->d[1] = set_word(r->d[1], rd16(m, a3 + 0xCu));  /* 0x0180D0 */
                r->d[2] = set_word(r->d[2], rd16(m, a3 + 4u));    /* 0x0180D4 */
                push_long(m, r, r->a[1]);             /* 0x0180D8 */
                push_long(m, r, 0x0180E0u);            /* 0x0180DC */
                if (Kk_0075CC(m, r) != 0)
                    return -1;
                r->a[1] = rd32(m, r->a[7]);            /* 0x0180E0 */
                r->a[7] += 4u;
            }
            r->d[0] = set_word(r->d[0], rd16(m, r->a[4])); /* 0x0180E4 */
            if ((uint16_t)r->d[0] == rd16(m, a2 + 0x62u)) { /* 0x0180E8, 0x0180EC */
                r->a[1] += 0xCu;                          /* 0x0180EE */
                if ((int16_t)rd16(m, r->a[1]) < 0)         /* 0x0180F2, 0x0180F4 */
                    r->a[1] = rd32(m, r->a[1] + 2u);       /* 0x0180F6 */
            }
            wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 8u));   /* 0x0180FA */
            r->a[0] = rd32(m, a2 + 0xAAu);                /* 0x018100 */
            push_long(m, r, 0x018108u);                   /* 0x018104 */
            if (Kk_0075F8(m, r) != 0)
                return -1;
            if ((uint16_t)r->d[7])                        /* 0x018108, 0x01810A */
                break;
            if (!(rd8(m, a2 + 3u) & 1u) && rd8(m, r->a[4] + 6u) == 2u) { /* 0x01810E, 0x018114, 0x018118, 0x01811E */
                /* 0x018122 (no capture reaches it yet, not counted) */
                r->d[0] = ((uint32_t)(rd8(m, a2 + 0xCu) & 1u) << 16) |
                          (uint16_t)(rd16(m, a3 + 0x14u) + 8u); /* 0x018122–0x018132 */
                r->d[2] = set_word(r->d[2], rd16(m, a2 + 0xAEu)); /* 0x018136 */
                r->d[3] = set_word(r->d[3], (uint16_t)(rd16(m, a2 + 8u) + 0x40u)); /* 0x01813A, 0x01813E */
                push_long(m, r, r->a[1]);                  /* 0x018142 */
                push_long(m, r, 0x01814Cu);                /* 0x018146 */
                if (Kk_03D3EE(m, r) != 0)
                    return -1;
                r->a[1] = rd32(m, r->a[7]);                /* 0x01814C */
                r->a[7] += 4u;
                wr8(m, a2 + 3u, rd8(m, a2 + 3u) | 1u);    /* 0x018150 */
                push_long(m, r, r->a[1]);                  /* 0x018156 */
                r->a[0] = r->a[4];                         /* 0x01815A */
                r->a[1] = rd32(m, a2 + 0x6Cu);            /* 0x01815C */
                push_long(m, r, 0x018166u);                /* 0x018160 */
                if (Kk_03CF3E(m, r) != 0)
                    return -1;
                r->a[1] = rd32(m, r->a[7]);                /* 0x018166 */
                r->a[7] += 4u;
                push_long(m, r, r->d[0]);                  /* 0x01816A */
                r->d[0] = set_word(r->d[0], 0xDFu);        /* 0x01816E */
                push_long(m, r, 0x018178u);                /* 0x018172 */
                if (Kk_007C16(m, r) != 0)
                    return -1;
                r->d[0] = rd32(m, r->a[7]);                /* 0x018178 */
                r->a[7] += 4u;
                push_long(m, r, r->d[0]);                  /* 0x01817C */
                r->d[0] = set_word(r->d[0], 0xA9u);        /* 0x018180 */
                push_long(m, r, 0x01818Au);                /* 0x018184 */
                if (Kk_007C16(m, r) != 0)
                    return -1;
                r->d[0] = rd32(m, r->a[7]);                /* 0x01818A */
                r->a[7] += 4u;
                if (!(uint16_t)r->d[6] && (int16_t)rd16(m, a3 + 0x60u) < 0) { /* 0x01818E–0x018196 */
                    wr16(m, a2 + 0x64u, 0x1Eu);           /* 0x018198 */
                    wr8(m, r->a[5] + 0x139Au, 0xFFu);      /* 0x01819E */
                    r->d[6] = UINT32_MAX;                  /* 0x0181A2 */
                }
            }
        }
        /* 0x0181A4 (no capture reaches it yet, not counted) */
        push_long(m, r, a3);                              /* 0x0181A4 movem.l d6/a1/a3,-(sp) */
        push_long(m, r, r->a[1]);
        push_long(m, r, r->d[6]);
        push_long(m, r, 0x0181ACu);                       /* 0x0181A8 */
        if (Kk_0066DE(m, r) != 0)
            return -1;
        r->d[6] = rd32(m, r->a[7]);                        /* 0x0181AC */
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[3] = rd32(m, r->a[7] + 8u);
        r->a[7] += 12u;
        if ((uint16_t)r->d[7] == 0xFFFFu) {                /* 0x0181B0, 0x0181B4 */
            r->d[7] = 0xFFFFFFFEu;                        /* 0x0181B8 */
            wr8(m, a2 + 2u, rd8(m, a2 + 2u) & ~4u);       /* 0x0181BA */
            wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));     /* 0x0181C0 */
        }                                                 /* 0x0181C6 */
    }
    wr8(m, a2 + 3u, rd8(m, a2 + 3u) & ~5u);             /* 0x0181CA, 0x0181D0 */
    wr32(m, a2 + 0x34u, 0u);                           /* 0x0181D6 */
    wr32(m, a2 + 0x38u, 0u);                           /* 0x0181DA */
    wr32(m, a2 + 0x3Cu, 0u);                           /* 0x0181DE */
    while ((int32_t)rd32(m, a2 + 8u) > 0) {             /* 0x0181E2, 0x0181E6 */
        /* 0x0181EC (no capture reaches it yet, not counted) */
        if (!rd32(m, a2 + 0x40u) && rd8(m, r->a[4] + 6u) == 3u) { /* 0x0181EC, 0x0181F0, 0x0181F2, 0x0181F8 */
            wr16(m, a2 + 8u, (uint16_t)(rd16(m, a2 + 8u) + 1u)); /* 0x0181FA */
            wr32(m, a2 + 0x40u, rd32(m, a2 + 0x50u));   /* 0x0181FE */
        }
        push_long(m, r, 0x018208u);                    /* 0x018204 */
        if (Kk_0066DE(m, r) != 0)
            return -1;
    }                                                  /* 0x018208 */
    r->pc = 0x005A70u;                                 /* 0x0181E8 jmp $5a70 */
    return 0;
}
