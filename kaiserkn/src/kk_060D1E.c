/* ROM 0x060D1E: initialize ending cutscene task 1 (palette, text, sprites) and yield one frame. */
#include "kk_auto.h"

static int yield_060D1E(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

/* ROM 0x048196: update low nibble of 4x0xE0 words in GFX RAM 0x62B000 + (int16_t)(A5-0x7EF8) from each nibble of D0.w. */
static int sKk_048196(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 12u;                                   /* 0x048196 movem.l d2-d4,-(a7) */
    uint32_t a0 = 0x0062B000u + (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x04819C..0x0481A2 */
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d4w = 3u;                                             /* 0x04819A moveq #$3,d4 */

    r->a[7] = sp;
    wr32(m, sp + 0u, r->d[2]);
    wr32(m, sp + 4u, r->d[3]);
    wr32(m, sp + 8u, r->d[4]);

    for (;;) {
        d0w = (uint16_t)((d0w << 4) | (d0w >> 12));                /* 0x0481A6 rol.w #$4,d0 */
        d1w = d0w & 0x000Fu;                                       /* 0x0481A8..0x0481AA move.w d0,d1 ; andi.w #$f,d1 */
        if (d1w != 0u) {                                           /* 0x0481AE beq.b $481d0 */
            uint16_t d3w = 0x00DFu;                                /* 0x0481B8 move.w #$df,d3 */
            d1w |= (uint16_t)(rd16(m, a0) & 0xFFF0u);              /* 0x0481B0..0x0481B6 */
            for (;;) {
                wr16(m, a0, d1w);                                  /* 0x0481BC move.w d1,(a0)+ */
                a0 += 2u;
                d3w = (uint16_t)(d3w - 1u);                        /* 0x0481BE dbra d3,$481bc */
                if (d3w == 0xFFFFu) {
                    break;
                }
            }
            a0 += 0x40u;                                           /* 0x0481C2 lea.l $40(a0),a0 */
        } else {
            a0 += 0x0200u;                                         /* 0x0481D0 lea.l $200(a0),a0 */
        }
        d4w = (uint16_t)(d4w - 1u);                                /* 0x0481C6/0x0481D4 dbra d4,$481a6 */
        if (d4w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->d[2] = rd32(m, sp + 0u);                                    /* 0x0481CA/0x0481D8 movem.l (a7)+,d2-d4 */
    r->d[3] = rd32(m, sp + 4u);
    r->d[4] = rd32(m, sp + 8u);
    r->a[7] = sp + 12u;
    r->a[7] += 4u;                                                 /* 0x0481CE/0x0481DC rts */
    return 0;
}

/* ROM 0x05C6D8: dispatch cutscene text helper (delegates to 0x056CE4 when ROM flag 0x1FFFFE != 1). */
static int sKk_05C6D8(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, 0x001FFFFEu) != 1u) {                              /* 0x05C6D8..0x05C6E0 */
        return Kk_056CE4(m, r);
    }
    /* 0x05C6E4 (no capture reaches it yet, not counted) */
    return -1;
}

/* ROM 0x05FB8A: advance and draw animated UI/HUD sprite slot indexed by D0[23:16]. */
static int sKk_05FB8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp, a0, a1, a2;
    uint16_t d1w, d2w;
    int16_t w;

    if (rd8(m, a5 + 0x67C2u) == 0x44u) {                           /* 0x05FB8A..0x05FB90 */
        r->a[7] += 4u;                                             /* 0x05FC46 rts */
        return 0;
    }

    sp = r->a[7] - 52u;                                            /* 0x05FB94 movem.l d0-d7/a0-a4,-(a7) */
    r->a[7] = sp;
    wr32(m, sp + 0u, r->d[0]);
    wr32(m, sp + 4u, r->d[1]);
    wr32(m, sp + 8u, r->d[2]);
    wr32(m, sp + 12u, r->d[3]);
    wr32(m, sp + 16u, r->d[4]);
    wr32(m, sp + 20u, r->d[5]);
    wr32(m, sp + 24u, r->d[6]);
    wr32(m, sp + 28u, r->d[7]);
    wr32(m, sp + 32u, r->a[0]);
    wr32(m, sp + 36u, r->a[1]);
    wr32(m, sp + 40u, r->a[2]);
    wr32(m, sp + 44u, r->a[3]);
    wr32(m, sp + 48u, r->a[4]);

    d2w = (uint16_t)(((r->d[0] >> 16) & 0xFFu) * 4u);              /* 0x05FB98..0x05FBA2 */
    a0 = rd32(m, 0x0005F884u + (uint32_t)(int32_t)(int16_t)d2w);   /* 0x05FBA4..0x05FBAA */
    r->a[0] = a0;
    wr8(m, a0 + 0x0Eu, (uint8_t)r->d[1]);                          /* 0x05FBAC move.b d1,$e(a0) */
    d1w = rd16(m, a0 + 4u);                                        /* 0x05FBB0 move.w $4(a0),d1 */
    a1 = rd32(m, a0);                                              /* 0x05FBB4 movea.l (a0),a1 */
    r->a[1] = a1;

    if ((int16_t)d1w >= (int16_t)rd16(m, a1)) {                    /* 0x05FBB6..0x05FBBC */
        if ((int8_t)rd8(m, a0 + 0x0Eu) < 0 ||                      /* 0x05FBC0..0x05FBD2 */
            rd8(m, a0 + 0x0Fu) != rd8(m, a0 + 0x0Eu)) {
            uint32_t cur = rd32(m, a0 + 6u) + 2u;                  /* 0x05FBD6 addq.l #$2,$6(a0) */
            uint8_t step = (uint8_t)(rd8(m, a0 + 0x0Fu) + 1u);     /* 0x05FBDA addq.b #$1,$f(a0) */
            wr32(m, a0 + 6u, cur);
            wr8(m, a0 + 0x0Fu, step);
            a2 = cur;                                              /* 0x05FBDE movea.l $6(a0),a2 */
            if ((int16_t)rd16(m, a2) < 0) {                        /* 0x05FBE2..0x05FBE4 */
                if ((int32_t)r->d[0] < 0) {                        /* 0x05FBE8..0x05FBEA */
                    wr32(m, a0 + 6u, cur - 2u);
                    wr8(m, a0 + 0x0Fu, (uint8_t)(step - 1u));
                } else {
                    wr32(m, a0 + 6u, rd32(m, a0 + 0x0Au));         /* 0x05FBFA move.l $a(a0),$6(a0) */
                    wr8(m, a0 + 0x0Fu, 0u);                        /* 0x05FC00 move.b #$0,$f(a0) */
                }
            }
            wr16(m, a0 + 4u, 0u);                                  /* 0x05FC0A move.w #$0,$4(a0) */
        }
    }

    a2 = rd32(m, a0 + 6u);                                         /* 0x05FC10 movea.l $6(a0),a2 */
    w = (int16_t)rd16(m, a2);
    if (w != 0) {                                                  /* 0x05FC14..0x05FC16 */
        r->d[0] = set_word(r->d[0], (uint16_t)w);                  /* 0x05FC1A move.w (a2),d0 */
        r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a1 + 2u) + rd16(m, a5 + 0x677Eu))); /* 0x05FC1C..0x05FC24 */
        r->d[3] = set_word(r->d[3], (uint16_t)(rd16(m, a1 + 4u) + rd16(m, a5 + 0x6782u))); /* 0x05FC20..0x05FC28 */
        r->d[5] = set_word(r->d[5], rd16(m, a1 + 6u));             /* 0x05FC2C move.w $6(a1),d5 */
        push_long(m, r, r->a[0]);                                  /* 0x05FC30 movem.l a0,-(a7) */
        push_long(m, r, 0x0005FC3Au);                              /* 0x05FC34 jsr $3e3c.l */
        if (Kk_003E3C(m, r) < 0) {
            return -1;
        }
        a0 = rd32(m, r->a[7]);                                     /* 0x05FC3A movem.l (a7)+,a0 */
        r->a[7] += 4u;
    }

    wr16(m, a0 + 4u, (uint16_t)(rd16(m, a0 + 4u) + 1u));           /* 0x05FC3E addq.w #$1,$4(a0) */

    sp = r->a[7];                                                  /* 0x05FC42 movem.l (a7)+,d0-d7/a0-a4 */
    r->d[0] = rd32(m, sp + 0u);
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 12u);
    r->d[4] = rd32(m, sp + 16u);
    r->d[5] = rd32(m, sp + 20u);
    r->d[6] = rd32(m, sp + 24u);
    r->d[7] = rd32(m, sp + 28u);
    r->a[0] = rd32(m, sp + 32u);
    r->a[1] = rd32(m, sp + 36u);
    r->a[2] = rd32(m, sp + 40u);
    r->a[3] = rd32(m, sp + 44u);
    r->a[4] = rd32(m, sp + 48u);
    r->a[7] = sp + 52u;
    r->a[7] += 4u;                                                 /* 0x05FC46 rts */
    return 0;
}

/* ROM 0x06118C: draw cutscene sprite slot 0x03. */
static int sKk_06118C(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 3u;                                                  /* 0x06118C moveq #$3,d0 */
    r->d[4] = 3u;                                                  /* 0x06118E moveq #$3,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x061190 move.b #$ff,d1 */
    push_long(m, r, 0x0006119Au);                                  /* 0x061194 jsr $5fb8a.l */
    if (sKk_05FB8A(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                 /* 0x06119A rts */
    return 0;
}

int Kk_060D1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x060D1Eu: goto L_060D1E;
    case 0x060DA4u:
    case 0x060DF0u:
    case 0x060E18u:
    case 0x060E56u:
    case 0x060E74u:
    case 0x060E9Eu:
    case 0x060F46u:
    case 0x060F82u:
    case 0x060F90u:
    case 0x060FAEu:
    case 0x06104Eu:
    case 0x061062u:
    case 0x06107Eu:
    case 0x061088u:
    case 0x0610A2u:
    case 0x0610C0u:
    case 0x0610D4u:
    case 0x0610ECu:
    case 0x061104u:
    case 0x061124u:
        /* 0x060DA4..0x061124 (no capture reaches it yet, not counted) */
        return -1;
    default:
        return -1;
    }

L_060D1E:
    r->d[0] = set_word(r->d[0], 0x1245u);                          /* 0x060D1E move.w #$1245,d0 */
    push_long(m, r, 0x00060D28u);                                  /* 0x060D22 jsr $48196.l */
    if (sKk_048196(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x0003u);                          /* 0x060D28 move.w #$3,d0 */
    push_long(m, r, 0x00060D32u);                                  /* 0x060D2C jsr $5fd28.l */
    if (Kk_05FD28(m, r) != 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x30E0u);                          /* 0x060D32 move.w #$30e0,d0 */
    push_long(m, r, 0x00060D3Cu);                                  /* 0x060D36 jsr $4817c.l */
    if (Kk_04817C(m, r) != 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0xFF04u);                          /* 0x060D3C move.w #$ff04,d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                          /* 0x060D40 move.w #$3,d1 */
    push_long(m, r, 0x00060D4Au);                                  /* 0x060D44 jsr $5c6d8.l */
    if (sKk_05C6D8(m, r) != 0)
        return -1;

    r->a[0] = 0x00065276u;                                         /* 0x060D4A lea.l $65276.l,a0 */
    r->d[0] = set_word(r->d[0], 0x0000u);                          /* 0x060D50 move.w #$0,d0 */
    push_long(m, r, 0x00060D5Au);                                  /* 0x060D54 jsr $65640.l */
    if (Kk_065640(m, r) != 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x0003u);                          /* 0x060D5A move.w #$3,d0 */
    push_long(m, r, 0x00060D64u);                                  /* 0x060D5E jsr $65640.l */
    if (Kk_065640(m, r) != 0)
        return -1;

    r->d[0] = 3u;                                                  /* 0x060D64 moveq #$3,d0 */
    r->d[4] = 0u;                                                  /* 0x060D66 moveq #$0,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x060D68 move.b #$ff,d1 */
    wr16(m, a5 + 0x677Eu, 0x0000u);                                /* 0x060D6C move.w #$0,$677e(a5) */
    wr16(m, a5 + 0x6782u, 0x0000u);                                /* 0x060D72 move.w #$0,$6782(a5) */
    push_long(m, r, 0x00060D7Eu);                                  /* 0x060D78 jsr $5fb48.l */
    if (Kk_05FB48(m, r) != 0)
        return -1;

    r->d[0] = 0x00010004u;                                         /* 0x060D7E move.l #$10004,d0 */
    r->d[4] = 0u;                                                  /* 0x060D84 moveq #$0,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x060D86 move.b #$ff,d1 */
    push_long(m, r, 0x00060D90u);                                  /* 0x060D8A jsr $5fb48.l */
    if (Kk_05FB48(m, r) != 0)
        return -1;

    push_long(m, r, 0x00060D96u);                                  /* 0x060D90 jsr $6118c.l */
    if (sKk_06118C(m, r) < 0)
        return -1;

    push_long(m, r, 0x00060D9Cu);                                  /* 0x060D96 jsr $6119c.l */
    if (Kk_06119C(m, r) != 0)
        return -1;

    return yield_060D1E(m, r, 0x0001u, 0x00060DA4u);               /* 0x060D9C..0x060DA0 */
}
