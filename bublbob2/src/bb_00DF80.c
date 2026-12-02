/* ROM 0x00DF80: enter the player character-select HUD state (state 4, substate 0):
 * initialize 5 HUD sprite slots at A6, clear bit 2 of 3 slots, queue palette
 * via 0x019852, set substate 1, and fall into the character-select tick at
 * 0x00E0C4 (input handling, cursor update via 0x00E1CE and timer via 0x00E246). */
#include "bb_auto.h"

#define SX(x) ((uint32_t)(int32_t)(int16_t)(uint16_t)(x))

/* ROM 0x019852: queue palette DMA (Line-A 0xA01F -> 0x0EA2BC -> 0x0ED85C). */
static int h_019852(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_a0 = r->a[0], sv_a6 = r->a[6];
    uint16_t w0 = (uint16_t)(rd16(m, sp + 6u) << 8);
    uint16_t w1 = (uint16_t)(rd16(m, sp + 4u) << 7);
    uint32_t frame_a6;

    r->a[7] = sp - 36u;
    frame_a6 = r->a[7];
    wr32(m, frame_a6 + 0x18u, 0x0001988Cu + SX(w1));
    wr32(m, frame_a6 + 0x14u, 0x00445000u + SX(w0));
    wr16(m, frame_a6 + 0x12u, 0x0020u);
    wr16(m, frame_a6 + 0x10u, 0x0004u);
    wr16(m, frame_a6 + 0x0Eu, 0x0004u);
    wr16(m, frame_a6 + 0x0Cu, 0x0004u);
    wr16(m, frame_a6 + 0x0Au, 0x0080u);
    wr32(m, frame_a6 + 0x06u, 0x00019880u);
    wr16(m, frame_a6 + 0x04u, (uint16_t)r->sr);
    wr32(m, frame_a6 + 0x00u, sv_a6);
    r->a[6] = frame_a6;
    push_long(m, r, 0x000EA2DAu);
    if (Bb_0ED85C(m, r) < 0)
        return -1;
    r->d[0] = sv_d0;
    r->d[1] = sv_d1;
    r->a[0] = sv_a0;
    r->a[6] = sv_a6;
    r->a[7] = sp + 4u;
    return 0;
}

/* ROM 0x00E1CE: update character-select HUD tiles (+4, +0x4E, +0x44) and queue palette. */
static int h_00E1CE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d7 = (uint16_t)r->d[7];
    uint16_t d0, d1;

    d0 = (uint16_t)(rd16(m, a6 + 0x2Au) + rd16(m, a6 + 0x2Cu)); /* 0x00E1CE-0x00E1D2 */
    wr16(m, a6 + 4u, rd16(m, 0x0000E210u + SX(d0) * 2u));       /* 0x00E1D6 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    push_word(m, r, d7);                                         /* 0x00E1DC */
    push_word(m, r, d0);                                         /* 0x00E1DE */
    push_long(m, r, 0x0000E1E6u);                                /* 0x00E1E0 */
    if (h_019852(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                               /* 0x00E1E6 */

    d0 = rd16(m, a6 + 0x2Au);                                    /* 0x00E1EA */
    wr8(m, a6 + 0x4Eu, rd8(m, 0x0000E242u + SX(d0)));            /* 0x00E1EE */
    d0 = (uint16_t)(d0 + rd16(m, a6 + 0x2Cu));                   /* 0x00E1F4 */
    d1 = (rd16(m, 0x000FFFFEu) == 1u) ? 0xFFF8u : 0u;            /* 0x00E1F8-0x00E204 */
    d0 = (uint16_t)(d0 + d1);                                    /* 0x00E206 */
    wr16(m, a6 + 0x44u, rd16(m, 0x0000E232u + SX(d0) * 2u));     /* 0x00E208 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[7] += 4u;                                               /* 0x00E20E rts */
    return 0;
}

/* ROM 0x00E246: update countdown digit tile at A6+0xC4 from A6+0x36 / 60. */
static void h_00E246(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint32_t d1 = rd16(m, a6 + 0x36u);                           /* 0x00E246 */
    uint16_t q, rem;

    if ((int16_t)d1 < 0)                                         /* 0x00E24A bpl */
        d1 = 0u;                                                 /* 0x00E24C */
    q = (uint16_t)(d1 / 0x3Cu);                                  /* 0x00E24E divu.w #$3c,d1 */
    rem = (uint16_t)(d1 % 0x3Cu);
    d1 = ((uint32_t)rem << 16) | q;
    wr16(m, a6 + 0xC4u, rd16(m, 0x0000E25Au + SX(q) * 2u));      /* 0x00E252 */
    r->d[1] = d1;
    r->a[7] += 4u;                                               /* 0x00E258 rts */
}

int Bb_00DF80(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a6 = r->a[6];
    uint32_t a0 = a6;                                            /* 0x00DF80 */
    uint16_t d7 = (uint16_t)r->d[7];
    uint16_t d0, d1, d2, d3, t;
    uint8_t b1, b2;

    r->a[0] = a0;
    wr16(m, a6 + 0x2Eu, rd16(m, 0x0000E0B2u + SX(d7) * 2u));     /* 0x00DF82 */
    wr16(m, a6 + 0x32u, 0x00D6u);                                /* 0x00DF8A */
    wr16(m, a6 + 0x24u, 0u);                                     /* 0x00DF90 */
    wr16(m, a6 + 0x22u, 0xFFFFu);                                /* 0x00DF96 */
    wr16(m, a6 + 0x36u, 0x0294u);                                /* 0x00DF9C */
    d0 = rd16(m, a4 + 0x6Eu);                                    /* 0x00DFA2 */
    wr16(m, a6 + 0x2Au, d0);                                     /* 0x00DFA6 */
    d1 = rd16(m, a4 + 0x66u);                                    /* 0x00DFAA */
    wr16(m, a6 + 0x2Cu, d1);                                     /* 0x00DFAE */
    d0 = (uint16_t)(d0 + d1);                                    /* 0x00DFB2 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    push_word(m, r, d7);                                         /* 0x00DFB4 */
    push_word(m, r, d0);                                         /* 0x00DFB6 */
    push_long(m, r, 0x0000DFBEu);                                /* 0x00DFB8 */
    if (h_019852(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                               /* 0x00DFBE */

    wr8(m, a0, 0x84u);                                           /* 0x00DFC2 */
    wr16(m, a0 + 0x12u, 0x0400u);                                /* 0x00DFC6 */
    wr8(m, a0 + 0x0Eu, rd8(m, 0x0000E0B6u + SX(d7)));            /* 0x00DFCC */
    wr16(m, a0 + 6u, rd16(m, a6 + 0x2Eu));                       /* 0x00DFD6 */
    wr16(m, a0 + 0x0Au, rd16(m, a6 + 0x32u));                    /* 0x00DFDC */
    wr8(m, a0, (uint8_t)((rd8(m, a0) & ~0x02u) | ((d7 & 1u) << 1))); /* 0x00DFE2 */

    a0 += 0x40u;                                                 /* 0x00DFE6 */
    wr8(m, a0, 0x84u);                                           /* 0x00DFEA */
    d0 = rd16(m, a4 + 0x6Eu);                                    /* 0x00DFEE */
    wr8(m, a0 + 0x0Eu, rd8(m, 0x0000E0B8u + SX(d0)));            /* 0x00DFF2 */
    wr16(m, a0 + 0x12u, 0x03FFu);                                /* 0x00DFFC */
    d0 = (uint16_t)(rd16(m, 0x0000E0BCu + SX(d7) * 2u) + rd16(m, a6 + 0x2Eu)); /* 0x00E002-0x00E008 */
    wr16(m, a0 + 6u, d0);                                        /* 0x00E00C */
    d0 = (uint16_t)(0xFFE8u + rd16(m, a6 + 0x32u));              /* 0x00E010-0x00E014 */
    wr16(m, a0 + 0x0Au, d0);                                     /* 0x00E018 */

    a0 += 0x40u;                                                 /* 0x00E01C */
    wr8(m, a0, 0x84u);                                           /* 0x00E020 */
    wr8(m, a0 + 0x0Eu, 0x6Cu);                                   /* 0x00E024 */
    wr16(m, a0 + 0x12u, 0x03FFu);                                /* 0x00E02A */

    a0 += 0x40u;                                                 /* 0x00E030 */
    wr8(m, a0, 0x84u);                                           /* 0x00E034 */
    wr8(m, a0 + 0x0Eu, 0u);                                      /* 0x00E038 */
    wr16(m, a0 + 4u, 0x113Fu);                                   /* 0x00E03E */
    wr8(m, a0 + 0x10u, 0u);                                      /* 0x00E044 */
    wr16(m, a0 + 0x12u, 0x03FFu);                                /* 0x00E04A */
    d0 = (uint16_t)(rd16(m, 0x0000E0C0u + SX(d7) * 2u) + rd16(m, a6 + 0x2Eu)); /* 0x00E050-0x00E056 */
    wr16(m, a0 + 6u, d0);                                        /* 0x00E05A */
    wr16(m, a0 + 0x0Au, rd16(m, a6 + 0x32u));                    /* 0x00E05E */

    a0 += 0x40u;                                                 /* 0x00E064 */
    wr8(m, a0, 0x84u);                                           /* 0x00E068 */
    wr8(m, a0 + 0x0Eu, 0x6Eu);                                   /* 0x00E06C */
    wr16(m, a0 + 4u, 0x0C20u);                                   /* 0x00E072 */
    wr16(m, a0 + 0x12u, 0x0401u);                                /* 0x00E078 */
    d0 = (uint16_t)(rd16(m, 0x0000E0BCu + SX(d7) * 2u) + rd16(m, a6 + 0x2Eu)); /* 0x00E07E-0x00E082 */
    wr16(m, a0 + 6u, d0);                                        /* 0x00E086 */
    wr16(m, a0 + 0x0Au, rd16(m, a6 + 0x32u));                    /* 0x00E08A */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;

    for (int i = 0; i < 3; i++) {                                /* 0x00E090-0x00E0A4 */
        a0 += 0x40u;
        wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x04u));
    }
    wr8(m, a5 + 0x0185u + SX(d7) * 2u, 1u);                      /* 0x00E0A8 */

    /* 0x00E0C4: character-select state tick */
    r->d[1] = 0u;                                                /* 0x00E0C4 moveq #0,d1 */
    t = (uint16_t)(rd16(m, a6 + 0x36u) - 1u);
    wr16(m, a6 + 0x36u, t);                                      /* 0x00E0C6 */
    if (t & 0x8000u) {                                           /* 0x00E0CA bmi.w 0x00E154 */
        /* 0x00E154 (no capture reaches it yet, not counted) */
        return -1;
    }
    a0 = rd32(m, 0x0000E1B8u + SX(d7) * 4u);                     /* 0x00E0CE */
    r->a[0] = a0;
    d1 = (uint16_t)((rd8(m, a0 + 1u) >> 2) & 3u);                /* 0x00E0D4 bfextu (a0){12:2},d1 */
    r->d[1] = d1;
    wr16(m, a6 + 0x84u, rd16(m, 0x0000E1C0u + SX(d1) * 2u));     /* 0x00E0D8 */
    b1 = (rd8(m, a0 + 2u) & 0x08u) ? 0xFFu : 0u;                 /* 0x00E0E0-0x00E0E6 */
    b2 = (rd8(m, a0 + 2u) & 0x04u) ? 0xFFu : 0u;                 /* 0x00E0E8-0x00E0EE */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | b1;
    d2 = (uint16_t)(int16_t)(int8_t)(uint8_t)(b2 - b1);          /* 0x00E0F0-0x00E0F2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    d3 = rd16(m, a6 + 0x2Au);                                    /* 0x00E0F4 */
    if ((int16_t)d2 == 0) {                                      /* 0x00E0F8 */
        /* 0x00E0FC (no capture reaches it yet, not counted) */
        for (;;) {
            if (rd8(m, a5 - 0x3280u) == 2u && rd16(m, a5 - 0x364Au) == d3) {
                d3 = (uint16_t)((d3 + 1u) & 3u);
                continue;
            }
            if (rd8(m, a5 - 0x327Fu) == 2u && rd16(m, a5 - 0x35CAu) == d3) {
                d3 = (uint16_t)((d3 + 1u) & 3u);
                continue;
            }
            break;
        }
    } else {
        for (;;) {                                               /* 0x00E120 */
            d3 = (uint16_t)((d3 + d2) & 3u);                     /* 0x00E124-0x00E12A */
            if (rd8(m, a5 - 0x3280u) == 2u && rd16(m, a5 - 0x364Au) == d3)
                continue;
            if (rd8(m, a5 - 0x327Fu) == 2u && rd16(m, a5 - 0x35CAu) == d3)
                continue;
            break;
        }
    }
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    wr16(m, a6 + 0x2Au, d3);                                     /* 0x00E14A */
    if (rd8(m, a0) & 0x10u) {                                    /* 0x00E14E */
        /* 0x00E154 (no capture reaches it yet, not counted) */
        return -1;
    }

    push_long(m, r, 0x0000E188u);                                /* 0x00E184 */
    if (h_00E1CE(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000E18Cu);                                /* 0x00E188 */
    h_00E246(m, r);
    r->a[7] += 4u;                                               /* 0x00E18C rts */
    return 0;
}
