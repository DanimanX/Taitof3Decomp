/* ROM 0x060D1E: ending cutscene 2 task script (texts 4-7): palettes, text writer 0x05C6D8, sprites, two zoomed scroll layers; one yield per frame. */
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

/* ROM 0x06118C: draw cutscene sprite slot 0x03. */
static int sKk_06118C(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 3u;                                                  /* 0x06118C moveq #$3,d0 */
    r->d[4] = 3u;                                                  /* 0x06118E moveq #$3,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x061190 move.b #$ff,d1 */
    push_long(m, r, 0x0006119Au);                                  /* 0x061194 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                 /* 0x06119A rts */
    return 0;
}

/* ROM 0x0025CA: mask D1/2 words at A0 with 0xFE00. */
static int sKk_0025CA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t mask = 0xFE00u;
    uint32_t d1 = r->d[1] >> 1;
    uint16_t cnt = (uint16_t)((d1 & 0xFFFFu) - 1u);
    uint32_t a0 = r->a[0];

    r->d[0] = set_word(r->d[0], mask);
    for (;;) {
        wr16(m, a0, (uint16_t)(rd16(m, a0) & mask));
        a0 += 2u;
        cnt = (uint16_t)(cnt - 1u);
        if (cnt == 0xFFFFu)
            break;
    }
    r->d[1] = (d1 & 0xFFFF0000u) | 0xFFFFu;
    r->a[0] = a0;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x002578: clear playfield 3 (0x613000), line scroll 3 (0x62A600), and line RAM. */
static int sKk_002578(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00613000u;
    r->d[1] = 0x00001000u;
    push_long(m, r, 0x0000258Au);
    Kk_001FC4(m, r);
    r->a[0] = 0x0062A600u;
    r->d[1] = 0x00000200u;
    r->d[0] = set_word(r->d[0], 0x003Fu);
    push_long(m, r, 0x000025A0u);
    Kk_001FC6(m, r);
    r->a[0] = 0x00624600u;
    r->d[1] = 0x00000200u;
    push_long(m, r, 0x000025B0u);
    sKk_0025CA(m, r);
    r->a[0] = (uint32_t)(0x00628600 + (int16_t)rd16(m, r->a[5] - 0x7EF8u));
    r->d[0] = set_word(r->d[0], 0x0080u);
    r->d[1] = 0x000001C0u;
    return Kk_001FC6(m, r);
}

/* ROM 0x002C92: save A0-A1 below the return address and find a free slot at A5-0x28C (1 = found). */
static int sKk_002C92(const f3mem_t *m, f3regs_t *r)
{
    uint32_t ret = rd32(m, r->a[7]);                               /* 0x002C92 */
    uint32_t a0;
    uint16_t cnt = 0x000Fu;
    int found = 0;

    r->a[7] += 4u;
    r->a[7] -= 8u;                                                 /* 0x002C94 */
    wr32(m, r->a[7], r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    push_long(m, r, ret);

    a0 = r->a[5] - 0x028Cu;                                        /* 0x002C9A */
    for (;;) {
        if (rd32(m, a0) == 0u) {                                   /* 0x002CA0 */
            found = 1;
            break;
        }
        a0 += 0x12u;
        cnt = (uint16_t)(cnt - 1u);                                /* 0x002CA8 */
        if (cnt == 0xFFFFu)
            break;
    }
    r->a[0] = a0;
    r->d[1] = cnt;
    r->a[7] += 4u;                                                 /* 0x002CAC */
    return found;
}

/* ROM 0x002CAE: advance A0 by 4 and assign the next non-zero sequence id at A5-0x16C. */
static void sKk_002CAE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w;

    r->a[0] += 4u;                                                 /* 0x002CAE */
    d1w = (uint16_t)(rd16(m, r->a[5] - 0x016Cu) + 1u);             /* 0x002CB0 */
    if (d1w == 0u) {
        /* 0x002CB8 (not run in this copy, not counted here: validated in another file) */
        r->d[1] = 1u;
        d1w = 1u;
    } else {
        r->d[1] = set_word(r->d[1], d1w);
    }
    wr16(m, r->a[5] - 0x016Cu, d1w);                               /* 0x002CBA */
    wr16(m, r->a[0], d1w);
    r->a[7] += 4u;
}

/* ROM 0x002CCE: queue a DMA slot at A5-0x28C (0x002D10/0x002D1E share it with other handlers). */
static int sKk_002CCE(const f3mem_t *m, f3regs_t *r, uint32_t ret, uint32_t handler)
{
    uint32_t sp = r->a[7];

    push_long(m, r, r->d[1]);                                      /* 0x002CCE */
    push_long(m, r, ret);
    if (!sKk_002C92(m, r)) {
        /* 0x002CFA (not run in this copy, not counted here: validated in another file) */
        r->a[0] = rd32(m, r->a[7]);
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->d[1] = rd32(m, r->a[7] + 8u);
        r->a[7] = sp + 4u;
        return 0;
    }
    r->a[1] = handler;                                             /* 0x002CD4 */
    wr32(m, r->a[0] + 6u, r->d[0]);                                /* 0x002CD8 */
    wr32(m, r->a[0] + 0x0Au, rd32(m, r->a[7] + 8u));
    wr32(m, r->a[0] + 0x0Eu, rd32(m, r->a[7] + 4u));
    push_long(m, r, 0x00002CEAu);
    sKk_002CAE(m, r);
    wr32(m, r->a[0] - 4u, r->a[1]);                                /* 0x002CEA */
    r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]);                                    /* 0x002CF2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                                             /* 0x002CF8 */
    return 0;
}

/* ROM 0x0481EE: compute scaled scroll coordinates in D2/D3 from D4 and A5-0x7EFA. */
static int sKk_0481EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = (r->d[4] >> 16) | (r->d[4] << 16);               /* 0x0481EE */
    uint16_t d0w = (uint16_t)d0;
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d3w = (uint16_t)r->d[3];
    uint16_t d1w = (uint16_t)((uint8_t)((uint8_t)r->d[4] - 0x80u) << 8);
    int flip = rd16(m, r->a[5] - 0x7EFAu) != 0u;                   /* 0x0481F2 */

    if (flip)
        d3w = (uint16_t)((0x00E0u - d3w) * 2u);                    /* 0x0481F8 */
    else
        d3w = (uint16_t)((0xFFFFu - d3w) * 2u);                    /* 0x04821A */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[3] = (uint32_t)((int32_t)(int16_t)d1w * (int32_t)(int16_t)d3w);
    if (flip)
        d2w = (uint16_t)(rd16(m, 0x000481DEu + (int32_t)(int16_t)d0w * 2) - d2w); /* 0x04820A */
    else
        d2w = (uint16_t)(d2w + rd16(m, 0x000481E6u + (int32_t)(int16_t)d0w * 2)); /* 0x04822A */
    d0w = (uint16_t)(r->d[4] & 0xFF00u);                           /* 0x048210 / 0x04822E */
    r->d[0] = set_word(d0, d0w);
    r->d[2] = (uint32_t)d0w * (uint32_t)d2w;                       /* 0x048214 / 0x048232 */
    if (flip)
        r->d[2] = 0u - r->d[2];                                    /* 0x048216 */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x048246: select layer buffer from D4 high word + A5-0x7EF8 and queue a tilemap DMA. */
static int sKk_048246(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[4] >> 16);                      /* 0x048246 */
    uint32_t a1 = rd32(m, 0x00048236u + (int32_t)(int16_t)d0w * 4); /* 0x04824A */

    a1 += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u);  /* 0x04824E */
    r->a[1] = a1;
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);                /* 0x048252 */
    r->d[0] = 0x000100DFu;
    if (d0w == 1u)
        sKk_002CCE(m, r, 0x00002D16u, 0x00002DBAu);                /* 0x048270 jmp $2d10 */
    else if (d0w == 3u)
        sKk_002CCE(m, r, 0x00002D24u, 0x00002DCEu);                /* 0x04827A jmp $2d1e */
    else
        sKk_002CCE(m, r, 0x00002CD2u, 0x00002DE2u);                /* 0x048266 jmp $2cce */
    return 0;
}

/* N flag that 0x061134 leaves for the bpl at 0x060E1E: move.w #$ffff,d1 (at the limit) or addi.l; with
   bit 4 of A5+0x67C2 clear only btst/bchg run, so N is still the caller's. */
static int neg_061134(const f3mem_t *m, const f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((rd8(m, a5 + 0x67C2u) & 0x10u) == 0u)
        return (r->sr & 8u) != 0u;
    if ((int16_t)rd16(m, a5 - 0x7ED4u) <= (int16_t)0xFFE0u)
        return 1;
    return (int32_t)(rd32(m, a5 + 0x67BAu) + 0x00010000u) < 0;
}

int Kk_060D1E(const f3mem_t *m, f3regs_t *r)
{
    int neg;
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x060D1Eu: goto L_060D1E;
    case 0x060DA4u: goto L_060DA4;
    case 0x060DF0u: goto L_060DF0;
    case 0x060E18u: goto L_060E18;
    case 0x060E56u: goto L_060E56;
    case 0x060E74u: goto L_060E74;
    case 0x060E9Eu: goto L_060E9E;
    case 0x060F46u: goto L_060F46;
    case 0x060F82u: goto L_060F82;
    case 0x060F90u: goto L_060F90;
    case 0x060F96u: goto L_060F96;
    case 0x060FAEu: goto L_060FAE;
    case 0x06104Eu: goto L_06104E;
    case 0x061062u: goto L_061062;
    case 0x061076u: goto L_061076;
    case 0x06107Eu: goto L_06107E;
    case 0x061088u: goto L_061088;
    case 0x0610A2u: goto L_0610A2;
    case 0x0610C0u: goto L_0610C0;
    case 0x0610D4u: goto L_0610D4;
    case 0x0610ECu: goto L_0610EC;
    case 0x061104u: goto L_061104;
    case 0x061124u: goto L_061124;
    case 0x060D4Au: goto L_060D4A;
    case 0x060DC2u: goto L_060DC2;
    case 0x060E04u: goto L_060E04;
    case 0x060E42u: goto L_060E42;
    case 0x060EB6u: goto L_060EB6;
    case 0x060EDAu: goto L_060EDA;
    case 0x060F6Au: goto L_060F6A;
    case 0x06101Cu: goto L_06101C;
    case 0x06106Eu: goto L_06106E;
    case 0x0610E4u: goto L_0610E4;
    case 0x0610F8u: goto L_0610F8;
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
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_060D4A:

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

L_060D90:
    push_long(m, r, 0x00060D96u);                                  /* 0x060D90 jsr $6118c.l */
    if (sKk_06118C(m, r) < 0)
        return -1;

    push_long(m, r, 0x00060D9Cu);                                  /* 0x060D96 jsr $6119c.l */
    if (Kk_06119C(m, r) != 0)
        return -1;

    return yield_060D1E(m, r, 0x0001u, 0x00060DA4u);               /* 0x060D9C..0x060DA0 */

L_060DA4:
    r->a[7] += 2u;                                                 /* 0x060DA4 addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x40u) != 0u) goto L_060D90;       /* 0x060DA6 btst.b #$6,$67c2(a5) ; 0x060DAC bne.b $60d90 */
    r->d[1] = 0x00u;                                               /* 0x060DAE moveq #$0,d1 */
    wr32(m, a5 + 0x67BAu, 0x00000000u);                            /* 0x060DB0 move.l #$0,$67ba(a5) */
L_060DB8:
    r->d[0] = set_word(r->d[0], 0x0004u);                          /* 0x060DB8 move.w #$4,d0 */
    push_long(m, r, 0x00060DC2u);                                  /* 0x060DBC jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_060DC2:
    if ((uint8_t)r->d[0] == 0xF0u) goto L_060DFA;                  /* 0x060DC2 cmpi.b #$f0,d0 ; 0x060DC6 beq.w $60dfa */
    push_long(m, r, r->d[1]);                                      /* 0x060DCA movem.l d1,-(a7) */
    wr32(m, a5 + 0x677Eu, rd32(m, a5 + 0x67BAu));                  /* 0x060DCE move.l $67ba(a5),$677e(a5) */
    push_long(m, r, 0x00060DD8u);                                  /* 0x060DD4 jsr $6119c(pc) */
    if (Kk_06119C(m, r) < 0) return -1;
    wr32(m, a5 + 0x677Eu, 0x00000000u);                            /* 0x060DD8 move.l #$0,$677e(a5) */
    push_long(m, r, 0x00060DE4u);                                  /* 0x060DE0 jsr $6118c(pc) */
    if (sKk_06118C(m, r) < 0) return -1;
    r->d[1] = rd32(m, r->a[7]);                                    /* 0x060DE4 movem.l (a7)+,d1 */
    r->a[7] += 4u;
    return yield_060D1E(m, r, 0x0001u, 0x00060DF0u);               /* 0x060DE8..0x060DEC move.w #$1,-(a7) ; jsr $a86 */
L_060DF0:
    r->a[7] += 2u;                                                 /* 0x060DF0 addq.l #$2,a7 */
    push_long(m, r, 0x00060DF6u);                                  /* 0x060DF2 jsr $61134(pc) */
    if (Kk_061134(m, r) < 0) return -1;
    goto L_060DB8;                                                 /* 0x060DF6 bra.w $60db8 */
L_060DFA:
    r->d[0] = set_word(r->d[0], 0x0004u);                          /* 0x060DFA move.w #$4,d0 */
    push_long(m, r, 0x00060E04u);                                  /* 0x060DFE jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_060E04:
    push_long(m, r, r->d[1]);                                      /* 0x060E04 movem.l d1,-(a7) */
    push_long(m, r, 0x00060E0Cu);                                  /* 0x060E08 jsr $6118c(pc) */
    if (sKk_06118C(m, r) < 0) return -1;
    r->d[1] = rd32(m, r->a[7]);                                    /* 0x060E0C movem.l (a7)+,d1 */
    r->a[7] += 4u;
    return yield_060D1E(m, r, 0x0001u, 0x00060E18u);               /* 0x060E10..0x060E14 move.w #$1,-(a7) ; jsr $a86 */
L_060E18:
    r->a[7] += 2u;                                                 /* 0x060E18 addq.l #$2,a7 */
    neg = neg_061134(m, r);
    push_long(m, r, 0x00060E1Eu);                                  /* 0x060E1A jsr $61134(pc) */
    if (Kk_061134(m, r) < 0) return -1;
    if (!neg) goto L_060DFA;                                       /* 0x060E1E bpl.b $60dfa (N left by the callee) */
    r->d[0] = 0x0001003Cu;                                         /* 0x060E20 move.l #$1003c,d0 */
    r->d[4] = 0x00u;                                               /* 0x060E26 moveq #$0,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x060E28 move.b #$ff,d1 */
    push_long(m, r, 0x00060E32u);                                  /* 0x060E2C jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
    wr16(m, a5 - 0x7ED4u, 0xFFE0u);                                /* 0x060E32 move.w #$ffe0,-$7ed4(a5) */
L_060E38:
    r->d[0] = set_word(r->d[0], 0x0004u);                          /* 0x060E38 move.w #$4,d0 */
    push_long(m, r, 0x00060E42u);                                  /* 0x060E3C jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_060E42:
    if ((int16_t)r->d[0] < 0) goto L_060E5C;                       /* 0x060E42 tst.w d0 ; 0x060E44 bmi.w $60e5c */
    push_long(m, r, 0x00060E4Eu);                                  /* 0x060E48 jsr $6116a.l */
    if (Kk_06116A(m, r) < 0) return -1;
    return yield_060D1E(m, r, 0x0001u, 0x00060E56u);               /* 0x060E4E..0x060E52 move.w #$1,-(a7) ; jsr $a86 */
L_060E56:
    r->a[7] += 2u;                                                 /* 0x060E56 addq.l #$2,a7 */
    goto L_060E38;                                                 /* 0x060E58 bra.w $60e38 */
L_060E5C:
    r->d[0] = set_word(r->d[0], 0x0048u);                          /* 0x060E5C move.w #$48,d0 */
L_060E60:
    push_long(m, r, r->d[0]);                                      /* 0x060E60 movem.l d0,-(a7) */
    push_long(m, r, 0x00060E68u);                                  /* 0x060E64 jsr $6118c(pc) */
    if (sKk_06118C(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x060E68 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    return yield_060D1E(m, r, 0x0001u, 0x00060E74u);               /* 0x060E6C..0x060E70 move.w #$1,-(a7) ; jsr $a86 */
L_060E74:
    r->a[7] += 2u;                                                 /* 0x060E74 addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));         /* 0x060E76 dbra d0,$60e60 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_060E60;
    push_long(m, r, 0x00064104u);                                  /* 0x060E7A move.l #$64104,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x060E80 move.w #$2b,-(a7) */
    push_long(m, r, 0x00060E88u);                                  /* 0x060E84 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x060E88 addq.l #$6,a7 */
L_060E8A:
    push_long(m, r, r->d[0]);                                      /* 0x060E8A movem.l d0,-(a7) */
    push_long(m, r, 0x00060E92u);                                  /* 0x060E8E jsr $6118c(pc) */
    if (sKk_06118C(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x060E92 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    return yield_060D1E(m, r, 0x0001u, 0x00060E9Eu);               /* 0x060E96..0x060E9A move.w #$1,-(a7) ; jsr $a86 */
L_060E9E:
    r->a[7] += 2u;                                                 /* 0x060E9E addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_060E8A;       /* 0x060EA0 btst.b #$5,$67c2(a5) ; 0x060EA6 bne.b $60e8a */
    r->d[0] = set_word(r->d[0], 0xFF05u);                          /* 0x060EA8 move.w #$ff05,d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                          /* 0x060EAC move.w #$3,d1 */
    push_long(m, r, 0x00060EB6u);                                  /* 0x060EB0 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_060EB6:
    r->d[5] = set_word(r->d[5], 0x0080u);                          /* 0x060EB6 move.w #$80,d5 */
    r->d[6] = set_word(r->d[6], 0x0080u);                          /* 0x060EBA move.w #$80,d6 */
    r->d[0] = 0x00u;                                               /* 0x060EBE moveq #$0,d0 */
    wr16(m, a5 + 0x677Eu, 0x0000u);                                /* 0x060EC0 move.w #$0,$677e(a5) */
    wr16(m, a5 + 0x6782u, 0x0000u);                                /* 0x060EC6 move.w #$0,$6782(a5) */
L_060ECC:
    push_long(m, r, r->d[0]);                                      /* 0x060ECC movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x0005u);                          /* 0x060ED0 move.w #$5,d0 */
    push_long(m, r, 0x00060EDAu);                                  /* 0x060ED4 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_060EDA:
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(r->d[5] + 0xFEu); /* 0x060EDA addi.b #$fe,d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] + 0x0400u));    /* 0x060EDE addi.w #$400,d5 */
    r->d[4] = 0x00u;                                               /* 0x060EE2 moveq #$0,d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[5]));    /* 0x060EE4 add.w d5,d4 */
    r->d[2] = set_word(r->d[2], 0x010Eu);                          /* 0x060EE6 move.w #$10e,d2 */
    r->d[3] = set_word(r->d[3], 0x007Au);                          /* 0x060EEA move.w #$7a,d3 */
    push_long(m, r, 0x00060EF4u);                                  /* 0x060EEE jsr $481ee.l */
    if (sKk_0481EE(m, r) < 0) return -1;
    push_long(m, r, 0x00060EFAu);                                  /* 0x060EF4 jsr $48246.l */
    if (sKk_048246(m, r) < 0) return -1;
    wr32(m, a5 - 0x7EE4u, r->d[2]);                                /* 0x060EFA move.l d2,-$7ee4(a5) */
    wr32(m, a5 - 0x7EECu, r->d[3]);                                /* 0x060EFE move.l d3,-$7eec(a5) */
    r->d[2] = set_word(r->d[2], 0x00B0u);                          /* 0x060F02 move.w #$b0,d2 */
    r->d[3] = set_word(r->d[3], 0x0090u);                          /* 0x060F06 move.w #$90,d3 */
    r->d[4] = 0x00010000u;                                         /* 0x060F0A move.l #$10000,d4 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)(r->d[6] + 0xFDu); /* 0x060F10 addi.b #$fd,d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + 0x0600u));    /* 0x060F14 addi.w #$600,d6 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[6]));    /* 0x060F18 add.w d6,d4 */
    push_long(m, r, 0x00060F20u);                                  /* 0x060F1A jsr $481ee.l */
    if (sKk_0481EE(m, r) < 0) return -1;
    push_long(m, r, 0x00060F26u);                                  /* 0x060F20 jsr $48246.l */
    if (sKk_048246(m, r) < 0) return -1;
    wr32(m, a5 - 0x7ED4u, r->d[2]);                                /* 0x060F26 move.l d2,-$7ed4(a5) */
    wr16(m, a5 - 0x7ED4u, (uint16_t)(rd16(m, a5 - 0x7ED4u) + 0xFFE0u)); /* 0x060F2A addi.w #$ffe0,-$7ed4(a5) */
    wr32(m, a5 - 0x7EDCu, r->d[3]);                                /* 0x060F30 move.l d3,-$7edc(a5) */
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x060F34 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    push_long(m, r, 0x00060F3Eu);                                  /* 0x060F38 jsr $611b0.l */
    if (Kk_0611B0(m, r) < 0) return -1;
    return yield_060D1E(m, r, 0x0001u, 0x00060F46u);               /* 0x060F3E..0x060F42 move.w #$1,-(a7) ; jsr $a86 */
L_060F46:
    r->a[7] += 2u;                                                 /* 0x060F46 addq.l #$2,a7 */
    if ((uint8_t)r->d[5] == 0x40u) goto L_060F54;                  /* 0x060F48 cmpi.b #$40,d5 ; 0x060F4C beq.w $60f54 */
    goto L_060ECC;                                                 /* 0x060F50 bra.w $60ecc */
L_060F54:
    wr16(m, a5 + 0x677Eu, 0x0000u);                                /* 0x060F54 move.w #$0,$677e(a5) */
    wr16(m, a5 + 0x6782u, 0x0000u);                                /* 0x060F5A move.w #$0,$6782(a5) */
L_060F60:
    r->d[0] = set_word(r->d[0], 0x0005u);                          /* 0x060F60 move.w #$5,d0 */
    push_long(m, r, 0x00060F6Au);                                  /* 0x060F64 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_060F6A:
    if ((uint8_t)r->d[0] != 0x40u) goto L_060F74;                  /* 0x060F6A cmpi.b #$40,d0 ; 0x060F6E bne.b $60f74 */
    push_long(m, r, 0x00060F74u);                                  /* 0x060F70 jsr $64004(pc) */
    if (Kk_064004(m, r) < 0) return -1;
L_060F74:
    if ((int16_t)r->d[0] < 0) goto L_060F88;                       /* 0x060F74 tst.w d0 ; 0x060F76 bmi.w $60f88 */
    return yield_060D1E(m, r, 0x0001u, 0x00060F82u);               /* 0x060F7A..0x060F7E move.w #$1,-(a7) ; jsr $a86 */
L_060F82:
    r->a[7] += 2u;                                                 /* 0x060F82 addq.l #$2,a7 */
    goto L_060F60;                                                 /* 0x060F84 bra.w $60f60 */
L_060F88:
    return yield_060D1E(m, r, 0x0048u, 0x00060F90u);               /* 0x060F88..0x060F8C move.w #$48,-(a7) ; jsr $a86 */
L_060F90:
    r->a[7] += 2u;                                                 /* 0x060F90 addq.l #$2,a7 */
    push_long(m, r, 0x00060F96u);                                  /* 0x060F92 jsr $64248(pc) : yields inside */
    r->pc = 0x00064248u;
    return Kk_064248(m, r);
L_060F96:                                                    /* after 0x064248 returns */
    push_long(m, r, 0x00064074u);                                  /* 0x060F96 move.l #$64074,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x060F9C move.w #$2b,-(a7) */
    push_long(m, r, 0x00060FA4u);                                  /* 0x060FA0 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x060FA4 addq.l #$6,a7 */
L_060FA6:
    return yield_060D1E(m, r, 0x0001u, 0x00060FAEu);               /* 0x060FA6..0x060FAA move.w #$1,-(a7) ; jsr $a86 */
L_060FAE:
    r->a[7] += 2u;                                                 /* 0x060FAE addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_060FA6;       /* 0x060FB0 btst.b #$5,$67c2(a5) ; 0x060FB6 bne.b $60fa6 */
    r->d[0] = 0x03A0001Fu;                                         /* 0x060FB8 move.l #$3a0001f,d0 */
    r->a[0] = 0x0005FE6Au;                                         /* 0x060FBE lea.l $5fe6a.l,a0 */
    push_long(m, r, 0x00060FCAu);                                  /* 0x060FC4 jsr $27fa.l */
    if (Kk_0027FA(m, r) < 0) return -1;
    wr16(m, a5 - 0x7EBCu, 0x0000u);                                /* 0x060FCA move.w #$0,-$7ebc(a5) */
    r->d[4] = 0x00000080u;                                         /* 0x060FD0 move.l #$80,d4 */
    push_long(m, r, 0x00060FDCu);                                  /* 0x060FD6 jsr $48246.l */
    if (sKk_048246(m, r) < 0) return -1;
    r->d[4] = 0x00010080u;                                         /* 0x060FDC move.l #$10080,d4 */
    push_long(m, r, 0x00060FE8u);                                  /* 0x060FE2 jsr $48246.l */
    if (sKk_048246(m, r) < 0) return -1;
    wr32(m, a5 - 0x7EE4u, 0x00000000u);                            /* 0x060FE8 move.l #$0,-$7ee4(a5) */
    wr32(m, a5 - 0x7EECu, 0x00000000u);                            /* 0x060FF0 move.l #$0,-$7eec(a5) */
    wr32(m, a5 - 0x7ED4u, 0x00000000u);                            /* 0x060FF8 move.l #$0,-$7ed4(a5) */
    wr32(m, a5 - 0x7EDCu, 0x00000000u);                            /* 0x061000 move.l #$0,-$7edc(a5) */
    push_long(m, r, 0x0006100Eu);                                  /* 0x061008 jsr $2578.l */
    if (sKk_002578(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0xFF06u);                          /* 0x06100E move.w #$ff06,d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                          /* 0x061012 move.w #$3,d1 */
    push_long(m, r, 0x0006101Cu);                                  /* 0x061016 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_06101C:
    r->a[0] = 0x00065276u;                                         /* 0x06101C lea.l $65276.l,a0 */
    r->d[0] = set_word(r->d[0], 0x0001u);                          /* 0x061022 move.w #$1,d0 */
    push_long(m, r, 0x0006102Cu);                                  /* 0x061026 jsr $65640.l */
    if (Kk_065640(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x0004u);                          /* 0x06102C move.w #$4,d0 */
    push_long(m, r, 0x00061036u);                                  /* 0x061030 jsr $65640.l */
    if (Kk_065640(m, r) < 0) return -1;
    push_long(m, r, 0x00064050u);                                  /* 0x061036 move.l #$64050,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x06103C move.w #$2b,-(a7) */
    push_long(m, r, 0x00061044u);                                  /* 0x061040 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x061044 addq.l #$6,a7 */
L_061046:
    return yield_060D1E(m, r, 0x0001u, 0x0006104Eu);               /* 0x061046..0x06104A move.w #$1,-(a7) ; jsr $a86 */
L_06104E:
    r->a[7] += 2u;                                                 /* 0x06104E addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_061046;       /* 0x061050 btst.b #$5,$67c2(a5) ; 0x061056 bne.w $61046 */
L_06105A:
    return yield_060D1E(m, r, 0x0001u, 0x00061062u);               /* 0x06105A..0x06105E move.w #$1,-(a7) ; jsr $a86 */
L_061062:
    r->a[7] += 2u;                                                 /* 0x061062 addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], 0x0006u);                          /* 0x061064 move.w #$6,d0 */
    push_long(m, r, 0x0006106Eu);                                  /* 0x061068 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_06106E:
    if ((int16_t)r->d[0] >= 0) goto L_06105A;                      /* 0x06106E tst.w d0 ; 0x061070 bpl.b $6105a */
    push_long(m, r, 0x00061076u);                                  /* 0x061072 jsr $64248(pc) : yields inside */
    r->pc = 0x00064248u;
    return Kk_064248(m, r);
L_061076:                                                    /* after 0x064248 returns */
    return yield_060D1E(m, r, 0x0014u, 0x0006107Eu);               /* 0x061076..0x06107A move.w #$14,-(a7) ; jsr $a86 */
L_06107E:
    r->a[7] += 2u;                                                 /* 0x06107E addq.l #$2,a7 */
    return yield_060D1E(m, r, 0x0005u, 0x00061088u);               /* 0x061080..0x061084 move.w #$5,-(a7) ; jsr $a86 */
L_061088:
    r->a[7] += 2u;                                                 /* 0x061088 addq.l #$2,a7 */
    r->a[0] = 0x00065276u;                                         /* 0x06108A lea.l $65276.l,a0 */
    r->d[0] = set_word(r->d[0], 0x0005u);                          /* 0x061090 move.w #$5,d0 */
    push_long(m, r, 0x0006109Au);                                  /* 0x061094 jsr $65640.l */
    if (Kk_065640(m, r) < 0) return -1;
    return yield_060D1E(m, r, 0x0005u, 0x000610A2u);               /* 0x06109A..0x06109E move.w #$5,-(a7) ; jsr $a86 */
L_0610A2:
    r->a[7] += 2u;                                                 /* 0x0610A2 addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], 0x0006u);                          /* 0x0610A4 move.w #$6,d0 */
    push_long(m, r, 0x000610AEu);                                  /* 0x0610A8 jsr $65640.l */
    if (Kk_065640(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x8002u);                          /* 0x0610AE move.w #$8002,d0 */
    push_long(m, r, 0x000610B8u);                                  /* 0x0610B2 jsr $65640.l */
    if (Kk_065640(m, r) < 0) return -1;
    return yield_060D1E(m, r, 0x0005u, 0x000610C0u);               /* 0x0610B8..0x0610BC move.w #$5,-(a7) ; jsr $a86 */
L_0610C0:
    r->a[7] += 2u;                                                 /* 0x0610C0 addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], 0x8008u);                          /* 0x0610C2 move.w #$8008,d0 */
    push_long(m, r, 0x000610CCu);                                  /* 0x0610C6 jsr $65640.l */
    if (Kk_065640(m, r) < 0) return -1;
    return yield_060D1E(m, r, 0x003Cu, 0x000610D4u);               /* 0x0610CC..0x0610D0 move.w #$3c,-(a7) ; jsr $a86 */
L_0610D4:
    r->a[7] += 2u;                                                 /* 0x0610D4 addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], 0xFF07u);                          /* 0x0610D6 move.w #$ff07,d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                          /* 0x0610DA move.w #$3,d1 */
    push_long(m, r, 0x000610E4u);                                  /* 0x0610DE jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_0610E4:
    return yield_060D1E(m, r, 0x0001u, 0x000610ECu);               /* 0x0610E4..0x0610E8 move.w #$1,-(a7) ; jsr $a86 */
L_0610EC:
    r->a[7] += 2u;                                                 /* 0x0610EC addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], 0x0007u);                          /* 0x0610EE move.w #$7,d0 */
    push_long(m, r, 0x000610F8u);                                  /* 0x0610F2 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_0610F8:
    if ((int16_t)r->d[0] >= 0) goto L_0610E4;                      /* 0x0610F8 tst.w d0 ; 0x0610FA bpl.b $610e4 */
    return yield_060D1E(m, r, 0x0020u, 0x00061104u);               /* 0x0610FC..0x061100 move.w #$20,-(a7) ; jsr $a86 */
L_061104:
    r->a[7] += 2u;                                                 /* 0x061104 addq.l #$2,a7 */
    push_long(m, r, 0x00064104u);                                  /* 0x061106 move.l #$64104,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x06110C move.w #$2b,-(a7) */
    push_long(m, r, 0x00061114u);                                  /* 0x061110 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x061114 addq.l #$6,a7 */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x04u)); /* 0x061116 bset.b #$2,$67c2(a5) */
L_06111C:
    return yield_060D1E(m, r, 0x0001u, 0x00061124u);               /* 0x06111C..0x061120 move.w #$1,-(a7) ; jsr $a86 */
L_061124:
    r->a[7] += 2u;                                                 /* 0x061124 addq.l #$2,a7 */
    if (rd8(m, a5 + 0x67C2u) == 0x44u) { r->pc = 0x0608D0u; return 0; } /* 0x061126 cmpi.b #$44,$67c2(a5) ; 0x06112C beq.w $608d0 */
    goto L_06111C;                                                 /* 0x061130 bra.w $6111c */
}
