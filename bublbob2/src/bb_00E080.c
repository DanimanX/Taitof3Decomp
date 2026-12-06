/* ROM 0x00E080: character-select HUD slot setup for one player: store the
 * position (A6+0x2E + D0, A6+0x32) in the slot at A0, hide the 3 following
 * slots (bclr bit 2), mark the player active at A5+0x185, and fall into the
 * character-select tick at 0x00E0C4 (input handling, cursor update via
 * 0x00E1CE, player-list skip loop via 0x00E18E/0x00E0FC and timer via
 * 0x00E246).
 * Fixed (Codewhale, stack check): Line-A frame: SR word and the PC the handler rewrites (0x0EA2CC) now match the ROM; 0x019852 helper now writes its movem/pea/word pushes.
 */

#include "bb_auto.h"

#define SX(x) ((uint32_t)(int32_t)(int16_t)(uint16_t)(x))

/* ROM 0x019852: queue palette DMA (Line-A 0xA01F -> 0x0EA2BC -> 0x0ED85C). */
static int h_019852(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_a0 = r->a[0], sv_a6 = r->a[6];
    uint16_t w0 = (uint16_t)(rd16(m, sp + 6u) << 8); /* 0x019856-0x01985A */
    uint16_t w1 = (uint16_t)(rd16(m, sp + 4u) << 7); /* 0x01985C-0x019860 */
    uint32_t frame_a6;

    r->a[7] = sp - 8u;                             /* 0x019852 movem.l d0-d1,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_d1);
    push_long(m, r, 0x0001988Cu + SX(w1));          /* 0x019862 pea.l $1988c(pc,d1.w) */
    push_long(m, r, 0x00445000u + SX(w0));          /* 0x019866 pea.l $445000(d0.w) */
    push_word(m, r, 0x0020u);                       /* 0x01986E */
    push_word(m, r, 0x0004u);                       /* 0x019872 */
    push_word(m, r, 0x0004u);                       /* 0x019876 */
    push_word(m, r, 0x0004u);                       /* 0x01987A */
    r->a[7] -= 8u;                                  /* 0x01987E Line-A $A01F frame */
    wr16(m, r->a[7] + 0u, 0x2700u);                 /* SR: supervisor, IPL 7 */
    wr32(m, r->a[7] + 2u, 0x00019882u);             /* PC after the opcode (0x0EA2CC) */
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                         /* 0x0EA2BC link.w a6,#0 */
    frame_a6 = r->a[7];
    r->a[6] = frame_a6;
    r->a[7] -= 8u;                                  /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    push_long(m, r, 0x000EA2DAu);                   /* 0x0EA2D4 jsr 0x0ED85C */
    if (Bb_0ED85C(m, r) < 0)
        return -1;
    r->a[6] = rd32(m, frame_a6);                    /* 0x0EA2E0 unlk a6 ; rte */
    r->a[7] = sp - 8u;                              /* 0x019882 adda.w #$10,a7 */
    sv_d0 = rd32(m, r->a[7] + 0u);                  /* 0x019886 movem.l (a7)+,d0-d1 */
    sv_d1 = rd32(m, r->a[7] + 4u);
    r->d[0] = sv_d0;
    r->d[1] = sv_d1;
    r->a[0] = sv_a0;
    r->a[6] = sv_a6;
    r->a[7] = sp + 4u;                              /* 0x01988A rts */
    return 0;
}

/* ROM 0x00E18E: advance the character id D3 to the next one not already taken
 * by the other player: while player (1 - D7)'s state byte (A5-0x3280 + 1-D7)
 * is 2 and its character word +0x6E (A5-0x364A + (1-D7)*0x80) equals D3,
 * D3 = (D3 + 1) & 3.  D0 is saved/restored (movem), so only D3 and SP change. */
static int h_00E18E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint16_t d3 = (uint16_t)r->d[3], d7 = (uint16_t)r->d[7], d0;

    for (;;) {
        d0 = (uint16_t)(1u - d7);                     /* 0x00E192-0x00E194 */
        if (rd8(m, a5 - 0x3280u + (uint32_t)(int32_t)(int16_t)d0) != 2u)
            break;                                    /* 0x00E196 bne */
        d0 = (uint16_t)(d0 << 7);                     /* 0x00E1A0 lsl.w #7 */
        if (rd16(m, a5 - 0x364Au + (uint32_t)(int32_t)(int16_t)d0) != d3)
            break;                                    /* 0x00E1A2 bne */
        d3 = (uint16_t)((d3 + 1u) & 3u);              /* 0x00E1AA-0x00E1AC */
    }                                                 /* 0x00E1B0 bra */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    r->a[7] = sp + 4u;                                /* 0x00E1B6 rts */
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

int Bb_00E080(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a6 = r->a[6];
    uint32_t a0 = r->a[0];
    uint16_t d7 = (uint16_t)r->d[7];
    uint16_t d0, d1, d2, d3, t;
    uint8_t b1, b2;

    r->d[1] = 0x0000003Cu;                                       /* 0x00E080 moveq #$3c,d1 */
    d0 = (uint16_t)((uint16_t)r->d[0] + rd16(m, a6 + 0x2Eu));    /* 0x00E082 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    wr16(m, a0 + 6u, d0);                                        /* 0x00E086 */
    wr16(m, a0 + 0x0Au, rd16(m, a6 + 0x32u));                    /* 0x00E08A */
    r->a[0] = a0;

    for (int i = 0; i < 3; i++) {                                /* 0x00E090-0x00E0A4 */
        a0 += 0x40u;
        wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x04u));
    }
    r->a[0] = a0;
    wr8(m, a5 + 0x0185u + SX(d7) * 2u, 1u);                      /* 0x00E0A8 */
    /* 0x00E0B0 bra.b 0x00E0C4 (0x00E0B2-0x00E0C2 is inline data) */

    /* 0x00E0C4: character-select state tick */
    r->d[1] = 0u;                                                /* 0x00E0C4 moveq #0,d1 */
    t = (uint16_t)(rd16(m, a6 + 0x36u) - 1u);
    wr16(m, a6 + 0x36u, t);                                      /* 0x00E0C6 */
    if (t & 0x8000u) {                                           /* 0x00E0CA bmi.w 0x00E154 */
        /* 0x00E154 (no capture reaches it yet, not counted): confirm the
         * character and start the game */
        d3 = rd16(m, a6 + 0x2Au);                                /* 0x00E154 */
        push_long(m, r, 0x0000E15Cu);                            /* 0x00E158 bsr 0x00E18E */
        h_00E18E(m, r);
        wr16(m, a4 + 0x6Eu, d3);                                 /* 0x00E15C */
        wr16(m, a6 + 0x2Au, d3);                                 /* 0x00E160 */
        wr16(m, a5 + 0x0184u + SX(d7) * 2u, 0u);                 /* 0x00E164 */
        push_long(m, r, a4);                                     /* 0x00E16C pea.l (a4) */
        /* 0x00E16E jsr 0x017876: untranslated (big); no capture reaches it
         * yet, not counted.  0x00E174-0x00E180 (adda.w #4,A7 ;
         * move.b #2,$CD80(A5,D7.w) ; bset.b D7,$2A2(A5)) follow it. */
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
        /* 0x00E0FC: skip the character ids the other player already took */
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

    push_long(m, r, 0x0000E188u);                                /* 0x00E184 bsr 0x00E1CE */
    if (h_00E1CE(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000E18Cu);                                /* 0x00E188 bsr 0x00E246 */
    h_00E246(m, r);
    r->a[7] += 4u;                                               /* 0x00E18C rts */
    return 0;
}
