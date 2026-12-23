/* ROM 0x0618F6: ending cutscene 4 task script (texts 0x0C-0x10): palettes, text writer 0x05C6D8, sprites, two zoomed scroll layers, background script player 0x05DBD6; one yield per frame. */
#include "kk_auto.h"

static int yield_0618F6(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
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

/* ROM 0x0024FE: clear tilemap buffer 0x611000 and attribute buffer 0x62A200. */
static int sKk_0024FE(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00611000u;                                         /* 0x0024FE lea.l $611000.l,a0 */
    r->d[1] = 0x00001000u;                                         /* 0x002504 move.l #$1000,d1 */
    push_long(m, r, 0x00002510u);                                  /* 0x00250A jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0)
        return -1;
    r->a[0] = 0x0062A200u;                                         /* 0x002510 lea.l $62a200.l,a0 */
    r->d[1] = 0x00000200u;                                         /* 0x002516 move.l #$200,d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x00251C move.w #$3f,d0 */
    return Kk_001FC6(m, r);                                        /* 0x002520 jmp $1fc6.l */
}

int Kk_0618F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0618F6u: goto L_0618F6;
    case 0x061968u: goto L_061968;
    case 0x0619A0u: goto L_0619A0;
    case 0x0619DCu: goto L_0619DC;
    case 0x0619FCu: goto L_0619FC;
    case 0x061A2Au: goto L_061A2A;
    case 0x061A70u: goto L_061A70;
    case 0x061AAEu: goto L_061AAE;
    case 0x061ACCu: goto L_061ACC;
    case 0x061AF6u: goto L_061AF6;
    case 0x061B96u: goto L_061B96;
    case 0x061BBCu: goto L_061BBC;
    case 0x061BDCu: goto L_061BDC;
    case 0x061BFEu: goto L_061BFE;
    case 0x061C88u: goto L_061C88;
    case 0x061CBAu: goto L_061CBA;
    case 0x061CCAu: goto L_061CCA;
    case 0x061CF2u: goto L_061CF2;
    case 0x061D14u: goto L_061D14;
    case 0x061D50u: goto L_061D50;
    case 0x061D62u: goto L_061D62;
    case 0x061D8Eu: goto L_061D8E;
    case 0x061DBAu: goto L_061DBA;
    case 0x06193Au: goto L_06193A;
    case 0x061990u: goto L_061990;
    case 0x0619C6u: goto L_0619C6;
    case 0x061A42u: goto L_061A42;
    case 0x061A4Cu: goto L_061A4C;
    case 0x061B14u: goto L_061B14;
    case 0x061B34u: goto L_061B34;
    case 0x061BC8u: goto L_061BC8;
    case 0x061C1Cu: goto L_061C1C;
    case 0x061C50u: goto L_061C50;
    case 0x061CA2u: goto L_061CA2;
    case 0x061CD6u: goto L_061CD6;
    case 0x061D48u: goto L_061D48;
    case 0x061D6Eu: goto L_061D6E;
    default:
        return -1;
    }

L_0618F6:
    r->d[0] = set_word(r->d[0], 0x1245u);                          /* 0x0618F6 move.w #$1245,d0 */
    push_long(m, r, 0x00061900u);                                  /* 0x0618FA jsr $48196.l */
    if (sKk_048196(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x0003u);                          /* 0x061900 move.w #$3,d0 */
    push_long(m, r, 0x0006190Au);                                  /* 0x061904 jsr $5fd28.l */
    if (Kk_05FD28(m, r) != 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x30E0u);                          /* 0x06190A move.w #$30e0,d0 */
    push_long(m, r, 0x00061914u);                                  /* 0x06190E jsr $4817c.l */
    if (Kk_04817C(m, r) != 0)
        return -1;

    r->a[0] = 0x000652D0u;                                         /* 0x061914 lea.l $652d0.l,a0 */
    r->d[0] = set_word(r->d[0], 0x0000u);                          /* 0x06191A move.w #$0,d0 */
    push_long(m, r, 0x00061924u);                                  /* 0x06191E jsr $65640.l */
    if (Kk_065640(m, r) != 0)
        return -1;

    r->d[0] = 3u;                                                  /* 0x061924 moveq #$3,d0 */
    push_long(m, r, 0x0006192Cu);                                  /* 0x061926 jsr $65640.l */
    if (Kk_065640(m, r) != 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0xFF0Cu);                          /* 0x06192C move.w #$ff0c,d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                          /* 0x061930 move.w #$3,d1 */
    push_long(m, r, 0x0006193Au);                                  /* 0x061934 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_06193A:

    r->d[0] = 7u;                                                  /* 0x06193A moveq #$7,d0 */
    r->d[4] = 0u;                                                  /* 0x06193C moveq #$0,d4 */
    wr16(m, a5 + 0x677Eu, 0x0000u);                                /* 0x06193E move.w #$0,$677e(a5) */
    wr16(m, a5 + 0x6782u, 0x0000u);                                /* 0x061944 move.w #$0,$6782(a5) */
    push_long(m, r, 0x00061950u);                                  /* 0x06194A jsr $5fb48.l */
    if (Kk_05FB48(m, r) != 0)
        return -1;

    push_long(m, r, 0x00061E52u);                                  /* 0x061950 move.l #$61e52,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x061956 move.w #$2b,-(a7) */
    push_long(m, r, 0x0006195Eu);                                  /* 0x06195A jsr $c56.w */
    if (Kk_000C56(m, r) != 0)
        return -1;
    r->a[7] += 6u;                                                 /* 0x06195E addq.l #$6,a7 */

L_061960:
    return yield_0618F6(m, r, 0x0001u, 0x00061968u);               /* 0x061960..0x061964 */

L_061968:
    r->a[7] += 2u;                                                 /* 0x061968 addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x40u) != 0u) goto L_061960;       /* 0x06196A btst.b #$6,$67c2(a5) ; 0x061970 bne.b $61960 */
    r->d[1] = set_word(r->d[1], 0x0000u);                          /* 0x061972 move.w #$0,d1 */
    r->d[0] = set_word(r->d[0], 0x0000u);                          /* 0x061976 move.w #$0,d0 */
    r->d[0] = 0x80008000u;                                         /* 0x06197A move.l #$80008000,d0 */
    push_long(m, r, 0x00061986u);                                  /* 0x061980 jsr $5dbd6.l */
    if (Kk_05DBD6(m, r) < 0) return -1;
L_061986:
    r->d[0] = set_word(r->d[0], 0x000Cu);                          /* 0x061986 move.w #$c,d0 */
    push_long(m, r, 0x00061990u);                                  /* 0x06198A jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_061990:
    push_long(m, r, 0x00061994u);                                  /* 0x061990 jsr $61e3c(pc) */
    if (Kk_061E3C(m, r) < 0) return -1;
    push_long(m, r, 0x00061998u);                                  /* 0x061994 jsr $61dc0(pc) */
    if (Kk_061DC0(m, r) < 0) return -1;
    return yield_0618F6(m, r, 0x0001u, 0x000619A0u);               /* 0x061998..0x06199C move.w #$1,-(a7) ; jsr $a86 */
L_0619A0:
    r->a[7] += 2u;                                                 /* 0x0619A0 addq.l #$2,a7 */
    if (rd16(m, a5 - 0x7ED4u) != 0x00C0u) goto L_061986;           /* 0x0619A2 cmpi.w #$c0,-$7ed4(a5) ; 0x0619A8 bne.b $61986 */
    r->d[0] = 0x0001000Au;                                         /* 0x0619AA move.l #$1000a,d0 */
    r->d[4] = 0x00u;                                               /* 0x0619B0 moveq #$0,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x0619B2 move.b #$ff,d1 */
    push_long(m, r, 0x000619BCu);                                  /* 0x0619B6 jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
L_0619BC:
    r->d[0] = set_word(r->d[0], 0x000Cu);                          /* 0x0619BC move.w #$c,d0 */
    push_long(m, r, 0x000619C6u);                                  /* 0x0619C0 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_0619C6:
    if ((int16_t)r->d[0] < 0) goto L_0619E0;                       /* 0x0619C6 tst.w d0 ; 0x0619C8 bmi.w $619e0 */
    push_long(m, r, 0x000619D0u);                                  /* 0x0619CC jsr $61e3c(pc) */
    if (Kk_061E3C(m, r) < 0) return -1;
    push_long(m, r, 0x000619D4u);                                  /* 0x0619D0 jsr $61eb8(pc) */
    if (Kk_061EB8(m, r) < 0) return -1;
    return yield_0618F6(m, r, 0x0001u, 0x000619DCu);               /* 0x0619D4..0x0619D8 move.w #$1,-(a7) ; jsr $a86 */
L_0619DC:
    r->a[7] += 2u;                                                 /* 0x0619DC addq.l #$2,a7 */
    goto L_0619BC;                                                 /* 0x0619DE bra.b $619bc */
L_0619E0:
    r->d[0] = set_word(r->d[0], 0x0040u);                          /* 0x0619E0 move.w #$40,d0 */
L_0619E4:
    push_long(m, r, r->d[1]);                                      /* 0x0619E4 movem.l d0-d1,-(a7) */
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x000619ECu);                                  /* 0x0619E8 jsr $61eb8(pc) */
    if (Kk_061EB8(m, r) < 0) return -1;
    push_long(m, r, 0x000619F0u);                                  /* 0x0619EC jsr $61e3c(pc) */
    if (Kk_061E3C(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0619F0 movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    return yield_0618F6(m, r, 0x0001u, 0x000619FCu);               /* 0x0619F4..0x0619F8 move.w #$1,-(a7) ; jsr $a86 */
L_0619FC:
    r->a[7] += 2u;                                                 /* 0x0619FC addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));         /* 0x0619FE dbra d0,$619e4 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_0619E4;
    push_long(m, r, 0x00064104u);                                  /* 0x061A02 move.l #$64104,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x061A08 move.w #$2b,-(a7) */
    push_long(m, r, 0x00061A10u);                                  /* 0x061A0C jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x061A10 addq.l #$6,a7 */
L_061A12:
    push_long(m, r, r->d[1]);                                      /* 0x061A12 movem.l d1,-(a7) */
    push_long(m, r, 0x00061A1Au);                                  /* 0x061A16 jsr $61eb8(pc) */
    if (Kk_061EB8(m, r) < 0) return -1;
    push_long(m, r, 0x00061A1Eu);                                  /* 0x061A1A jsr $61e3c(pc) */
    if (Kk_061E3C(m, r) < 0) return -1;
    r->d[1] = rd32(m, r->a[7]);                                    /* 0x061A1E movem.l (a7)+,d1 */
    r->a[7] += 4u;
    return yield_0618F6(m, r, 0x0001u, 0x00061A2Au);               /* 0x061A22..0x061A26 move.w #$1,-(a7) ; jsr $a86 */
L_061A2A:
    r->a[7] += 2u;                                                 /* 0x061A2A addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_061A12;       /* 0x061A2C btst.b #$5,$67c2(a5) ; 0x061A32 bne.b $61a12 */
    r->d[0] = set_word(r->d[0], 0xFF0Du);                          /* 0x061A34 move.w #$ff0d,d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                          /* 0x061A38 move.w #$3,d1 */
    push_long(m, r, 0x00061A42u);                                  /* 0x061A3C jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_061A42:
    r->d[0] = set_word(r->d[0], 0x000Du);                          /* 0x061A42 move.w #$d,d0 */
    push_long(m, r, 0x00061A4Cu);                                  /* 0x061A46 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_061A4C:
    if ((int16_t)r->d[0] < 0) goto L_061A76;                       /* 0x061A4C tst.w d0 ; 0x061A4E bmi.w $61a76 */
    r->d[0] = 0x8001000Au;                                         /* 0x061A52 move.l #$8001000a,d0 */
    r->d[4] = 0x00u;                                               /* 0x061A58 moveq #$0,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x061A5A move.b #$ff,d1 */
    push_long(m, r, 0x00061A64u);                                  /* 0x061A5E jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) return -1;
    push_long(m, r, 0x00061A68u);                                  /* 0x061A64 jsr $61e3c(pc) */
    if (Kk_061E3C(m, r) < 0) return -1;
    return yield_0618F6(m, r, 0x0001u, 0x00061A70u);               /* 0x061A68..0x061A6C move.w #$1,-(a7) ; jsr $a86 */
L_061A70:
    r->a[7] += 2u;                                                 /* 0x061A70 addq.l #$2,a7 */
    goto L_061A42;                                                 /* 0x061A72 bra.w $61a42 */
L_061A76:
    r->d[0] = 0x00010005u;                                         /* 0x061A76 move.l #$10005,d0 */
    r->d[4] = 0x00u;                                               /* 0x061A7C moveq #$0,d4 */
    push_long(m, r, 0x00061A84u);                                  /* 0x061A7E jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x0014u);                          /* 0x061A84 move.w #$14,d0 */
L_061A88:
    push_long(m, r, r->d[0]);                                      /* 0x061A88 movem.l d0,-(a7) */
    r->d[0] = 0x80010005u;                                         /* 0x061A8C move.l #$80010005,d0 */
    r->d[4] = 0x00u;                                               /* 0x061A92 moveq #$0,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x061A94 move.b #$ff,d1 */
    push_long(m, r, 0x00061A9Eu);                                  /* 0x061A98 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) return -1;
    push_long(m, r, 0x00061AA2u);                                  /* 0x061A9E jsr $61e3c(pc) */
    if (Kk_061E3C(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x061AA2 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    return yield_0618F6(m, r, 0x0001u, 0x00061AAEu);               /* 0x061AA6..0x061AAA move.w #$1,-(a7) ; jsr $a86 */
L_061AAE:
    r->a[7] += 2u;                                                 /* 0x061AAE addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));         /* 0x061AB0 dbra d0,$61a88 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_061A88;
    r->d[0] = set_word(r->d[0], 0x0048u);                          /* 0x061AB4 move.w #$48,d0 */
L_061AB8:
    push_long(m, r, r->d[1]);                                      /* 0x061AB8 movem.l d0-d1,-(a7) */
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x00061AC0u);                                  /* 0x061ABC jsr $61e3c(pc) */
    if (Kk_061E3C(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x061AC0 movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    return yield_0618F6(m, r, 0x0001u, 0x00061ACCu);               /* 0x061AC4..0x061AC8 move.w #$1,-(a7) ; jsr $a86 */
L_061ACC:
    r->a[7] += 2u;                                                 /* 0x061ACC addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));         /* 0x061ACE dbra d0,$61ab8 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_061AB8;
    push_long(m, r, 0x00064104u);                                  /* 0x061AD2 move.l #$64104,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x061AD8 move.w #$2b,-(a7) */
    push_long(m, r, 0x00061AE0u);                                  /* 0x061ADC jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x061AE0 addq.l #$6,a7 */
L_061AE2:
    push_long(m, r, r->d[1]);                                      /* 0x061AE2 movem.l d1,-(a7) */
    push_long(m, r, 0x00061AEAu);                                  /* 0x061AE6 jsr $61e3c(pc) */
    if (Kk_061E3C(m, r) < 0) return -1;
    r->d[1] = rd32(m, r->a[7]);                                    /* 0x061AEA movem.l (a7)+,d1 */
    r->a[7] += 4u;
    return yield_0618F6(m, r, 0x0001u, 0x00061AF6u);               /* 0x061AEE..0x061AF2 move.w #$1,-(a7) ; jsr $a86 */
L_061AF6:
    r->a[7] += 2u;                                                 /* 0x061AF6 addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_061AE2;       /* 0x061AF8 btst.b #$5,$67c2(a5) ; 0x061AFE bne.b $61ae2 */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x08u)); /* 0x061B00 bset.b #$3,$67c2(a5) */
    r->d[0] = set_word(r->d[0], 0xFF0Eu);                          /* 0x061B06 move.w #$ff0e,d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                          /* 0x061B0A move.w #$3,d1 */
    push_long(m, r, 0x00061B14u);                                  /* 0x061B0E jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_061B14:
    r->d[5] = set_word(r->d[5], 0x0080u);                          /* 0x061B14 move.w #$80,d5 */
    r->d[0] = 0x00u;                                               /* 0x061B18 moveq #$0,d0 */
    wr16(m, a5 + 0x677Eu, 0x0000u);                                /* 0x061B1A move.w #$0,$677e(a5) */
    wr16(m, a5 + 0x6782u, 0x0000u);                                /* 0x061B20 move.w #$0,$6782(a5) */
L_061B26:
    push_long(m, r, r->d[2]);                                      /* 0x061B26 movem.l d0/d2,-(a7) */
    push_long(m, r, r->d[0]);
    r->d[0] = set_word(r->d[0], 0x000Eu);                          /* 0x061B2A move.w #$e,d0 */
    push_long(m, r, 0x00061B34u);                                  /* 0x061B2E jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_061B34:
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(r->d[5] + 0xFEu); /* 0x061B34 addi.b #$fe,d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] + 0x0400u));    /* 0x061B38 addi.w #$400,d5 */
    r->d[4] = 0x00u;                                               /* 0x061B3C moveq #$0,d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[5]));    /* 0x061B3E add.w d5,d4 */
    r->d[2] = set_word(r->d[2], 0x0020u);                          /* 0x061B40 move.w #$20,d2 */
    r->d[3] = set_word(r->d[3], 0x0090u);                          /* 0x061B44 move.w #$90,d3 */
    push_long(m, r, 0x00061B4Eu);                                  /* 0x061B48 jsr $481ee.l */
    if (sKk_0481EE(m, r) < 0) return -1;
    push_long(m, r, 0x00061B54u);                                  /* 0x061B4E jsr $48246.l */
    if (sKk_048246(m, r) < 0) return -1;
    wr32(m, a5 - 0x7EE4u, r->d[2]);                                /* 0x061B54 move.l d2,-$7ee4(a5) */
    wr32(m, a5 - 0x7EECu, r->d[3]);                                /* 0x061B58 move.l d3,-$7eec(a5) */
    r->d[2] = set_word(r->d[2], 0xFFD8u);                          /* 0x061B5C move.w #$ffd8,d2 */
    r->d[3] = set_word(r->d[3], 0x00B0u);                          /* 0x061B60 move.w #$b0,d3 */
    r->d[4] = 0x00010000u;                                         /* 0x061B64 move.l #$10000,d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[5]));    /* 0x061B6A add.w d5,d4 */
    push_long(m, r, 0x00061B72u);                                  /* 0x061B6C jsr $481ee.l */
    if (sKk_0481EE(m, r) < 0) return -1;
    push_long(m, r, 0x00061B78u);                                  /* 0x061B72 jsr $48246.l */
    if (sKk_048246(m, r) < 0) return -1;
    wr32(m, a5 - 0x7ED4u, r->d[2]);                                /* 0x061B78 move.l d2,-$7ed4(a5) */
    wr16(m, a5 - 0x7ED4u, (uint16_t)(rd16(m, a5 - 0x7ED4u) + 0x00C0u)); /* 0x061B7C addi.w #$c0,-$7ed4(a5) */
    wr32(m, a5 - 0x7EDCu, r->d[3]);                                /* 0x061B82 move.l d3,-$7edc(a5) */
    push_long(m, r, 0x00061B8Au);                                  /* 0x061B86 jsr $61e3c(pc) */
    if (Kk_061E3C(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x061B8A movem.l (a7)+,d0/d2 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    return yield_0618F6(m, r, 0x0001u, 0x00061B96u);               /* 0x061B8E..0x061B92 move.w #$1,-(a7) ; jsr $a86 */
L_061B96:
    r->a[7] += 2u;                                                 /* 0x061B96 addq.l #$2,a7 */
    if ((uint8_t)r->d[5] == 0x40u) goto L_061BA2;                  /* 0x061B98 cmpi.b #$40,d5 ; 0x061B9C beq.w $61ba2 */
    goto L_061B26;                                                 /* 0x061BA0 bra.b $61b26 */
L_061BA2:
    wr16(m, a5 + 0x677Eu, 0x0000u);                                /* 0x061BA2 move.w #$0,$677e(a5) */
    wr16(m, a5 + 0x6782u, 0x0000u);                                /* 0x061BA8 move.w #$0,$6782(a5) */
L_061BAE:
    push_long(m, r, 0x00061BB2u);                                  /* 0x061BAE jsr $61e3c(pc) */
    if (Kk_061E3C(m, r) < 0) return -1;
    r->d[0] = 0x00u;                                               /* 0x061BB2 moveq #$0,d0 */
    return yield_0618F6(m, r, 0x0001u, 0x00061BBCu);               /* 0x061BB4..0x061BB8 move.w #$1,-(a7) ; jsr $a86 */
L_061BBC:
    r->a[7] += 2u;                                                 /* 0x061BBC addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], 0x000Eu);                          /* 0x061BBE move.w #$e,d0 */
    push_long(m, r, 0x00061BC8u);                                  /* 0x061BC2 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_061BC8:
    if ((int16_t)r->d[0] >= 0) goto L_061BAE;                      /* 0x061BC8 tst.w d0 ; 0x061BCA bpl.b $61bae */
    r->d[2] = set_word(r->d[2], 0x0040u);                          /* 0x061BCC move.w #$40,d2 */
L_061BD0:
    push_long(m, r, 0x00061BD4u);                                  /* 0x061BD0 jsr $61e3c(pc) */
    if (Kk_061E3C(m, r) < 0) return -1;
    return yield_0618F6(m, r, 0x0001u, 0x00061BDCu);               /* 0x061BD4..0x061BD8 move.w #$1,-(a7) ; jsr $a86 */
L_061BDC:
    r->a[7] += 2u;                                                 /* 0x061BDC addq.l #$2,a7 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u));         /* 0x061BDE dbra d2,$61bd0 */
    if ((uint16_t)r->d[2] != 0xFFFFu) goto L_061BD0;
    push_long(m, r, 0x00064104u);                                  /* 0x061BE2 move.l #$64104,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x061BE8 move.w #$2b,-(a7) */
    push_long(m, r, 0x00061BF0u);                                  /* 0x061BEC jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x061BF0 addq.l #$6,a7 */
L_061BF2:
    push_long(m, r, 0x00061BF6u);                                  /* 0x061BF2 jsr $61e3c(pc) */
    if (Kk_061E3C(m, r) < 0) return -1;
    return yield_0618F6(m, r, 0x0001u, 0x00061BFEu);               /* 0x061BF6..0x061BFA move.w #$1,-(a7) ; jsr $a86 */
L_061BFE:
    r->a[7] += 2u;                                                 /* 0x061BFE addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_061BF2;       /* 0x061C00 btst.b #$5,$67c2(a5) ; 0x061C06 bne.b $61bf2 */
    push_long(m, r, 0x00061C0Eu);                                  /* 0x061C08 jsr $24fe.l */
    if (sKk_0024FE(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0xFF0Fu);                          /* 0x061C0E move.w #$ff0f,d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                          /* 0x061C12 move.w #$3,d1 */
    push_long(m, r, 0x00061C1Cu);                                  /* 0x061C16 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_061C1C:
    r->d[0] = 0x06u;                                               /* 0x061C1C moveq #$6,d0 */
    r->d[4] = 0x00u;                                               /* 0x061C1E moveq #$0,d4 */
    push_long(m, r, 0x00061C26u);                                  /* 0x061C20 jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
    wr16(m, a5 + 0x677Eu, 0x0000u);                                /* 0x061C26 move.w #$0,$677e(a5) */
    wr16(m, a5 + 0x6782u, 0x0000u);                                /* 0x061C2C move.w #$0,$6782(a5) */
    push_long(m, r, 0x00061DD0u);                                  /* 0x061C32 move.l #$61dd0,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x061C38 move.w #$2b,-(a7) */
    push_long(m, r, 0x00061C40u);                                  /* 0x061C3C jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x061C40 addq.l #$6,a7 */
L_061C42:
    push_long(m, r, r->d[2]);                                      /* 0x061C42 movem.l d0/d2,-(a7) */
    push_long(m, r, r->d[0]);
    r->d[0] = set_word(r->d[0], 0x000Fu);                          /* 0x061C46 move.w #$f,d0 */
    push_long(m, r, 0x00061C50u);                                  /* 0x061C4A jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_061C50:
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(r->d[5] - 0xFFu); /* 0x061C50 subi.b #$ff,d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 0x0200u));    /* 0x061C54 subi.w #$200,d5 */
    r->d[4] = 0x00u;                                               /* 0x061C58 moveq #$0,d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[5]));    /* 0x061C5A add.w d5,d4 */
    r->d[2] = set_word(r->d[2], 0x0020u);                          /* 0x061C5C move.w #$20,d2 */
    r->d[3] = set_word(r->d[3], 0x0090u);                          /* 0x061C60 move.w #$90,d3 */
    push_long(m, r, 0x00061C6Au);                                  /* 0x061C64 jsr $481ee.l */
    if (sKk_0481EE(m, r) < 0) return -1;
    push_long(m, r, 0x00061C70u);                                  /* 0x061C6A jsr $48246.l */
    if (sKk_048246(m, r) < 0) return -1;
    wr32(m, a5 - 0x7EE4u, r->d[2]);                                /* 0x061C70 move.l d2,-$7ee4(a5) */
    wr32(m, a5 - 0x7EECu, r->d[3]);                                /* 0x061C74 move.l d3,-$7eec(a5) */
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x061C78 movem.l (a7)+,d0/d2 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    push_long(m, r, 0x00061C80u);                                  /* 0x061C7C jsr $61e3c(pc) */
    if (Kk_061E3C(m, r) < 0) return -1;
    return yield_0618F6(m, r, 0x0001u, 0x00061C88u);               /* 0x061C80..0x061C84 move.w #$1,-(a7) ; jsr $a86 */
L_061C88:
    r->a[7] += 2u;                                                 /* 0x061C88 addq.l #$2,a7 */
    if ((uint8_t)r->d[5] == 0x80u) goto L_061C94;                  /* 0x061C8A cmpi.b #$80,d5 ; 0x061C8E beq.w $61c94 */
    goto L_061C42;                                                 /* 0x061C92 bra.b $61c42 */
L_061C94:
    push_long(m, r, r->d[0]);                                      /* 0x061C94 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x000Fu);                          /* 0x061C98 move.w #$f,d0 */
    push_long(m, r, 0x00061CA2u);                                  /* 0x061C9C jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_061CA2:
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x061CA2 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    if ((int16_t)rd16(m, a5 + 0x67BAu) <= (int16_t)0xFF60u) goto L_061CBE; /* 0x061CA6 cmpi.w #$ff60,$67ba(a5) ; 0x061CAC ble.b $61cbe */
    push_long(m, r, 0x00061CB2u);                                  /* 0x061CAE jsr $61e3c(pc) */
    if (Kk_061E3C(m, r) < 0) return -1;
    return yield_0618F6(m, r, 0x0001u, 0x00061CBAu);               /* 0x061CB2..0x061CB6 move.w #$1,-(a7) ; jsr $a86 */
L_061CBA:
    r->a[7] += 2u;                                                 /* 0x061CBA addq.l #$2,a7 */
    goto L_061C94;                                                 /* 0x061CBC bra.b $61c94 */
L_061CBE:
    push_long(m, r, 0x00061CC2u);                                  /* 0x061CBE jsr $61e3c(pc) */
    if (Kk_061E3C(m, r) < 0) return -1;
    return yield_0618F6(m, r, 0x0001u, 0x00061CCAu);               /* 0x061CC2..0x061CC6 move.w #$1,-(a7) ; jsr $a86 */
L_061CCA:
    r->a[7] += 2u;                                                 /* 0x061CCA addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], 0x000Fu);                          /* 0x061CCC move.w #$f,d0 */
    push_long(m, r, 0x00061CD6u);                                  /* 0x061CD0 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_061CD6:
    if ((int16_t)r->d[0] >= 0) goto L_061CBE;                      /* 0x061CD6 tst.w d0 ; 0x061CD8 bpl.b $61cbe */
    r->d[0] = set_word(r->d[0], 0x0040u);                          /* 0x061CDA move.w #$40,d0 */
L_061CDE:
    push_long(m, r, r->d[1]);                                      /* 0x061CDE movem.l d0-d1,-(a7) */
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x00061CE6u);                                  /* 0x061CE2 jsr $61e3c(pc) */
    if (Kk_061E3C(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x061CE6 movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    return yield_0618F6(m, r, 0x0001u, 0x00061CF2u);               /* 0x061CEA..0x061CEE move.w #$1,-(a7) ; jsr $a86 */
L_061CF2:
    r->a[7] += 2u;                                                 /* 0x061CF2 addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));         /* 0x061CF4 dbra d0,$61cde */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_061CDE;
    push_long(m, r, 0x00064104u);                                  /* 0x061CF8 move.l #$64104,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x061CFE move.w #$2b,-(a7) */
    push_long(m, r, 0x00061D06u);                                  /* 0x061D02 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x061D06 addq.l #$6,a7 */
L_061D08:
    push_long(m, r, 0x00061D0Cu);                                  /* 0x061D08 jsr $61e3c(pc) */
    if (Kk_061E3C(m, r) < 0) return -1;
    return yield_0618F6(m, r, 0x0001u, 0x00061D14u);               /* 0x061D0C..0x061D10 move.w #$1,-(a7) ; jsr $a86 */
L_061D14:
    r->a[7] += 2u;                                                 /* 0x061D14 addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_061D08;       /* 0x061D16 btst.b #$5,$67c2(a5) ; 0x061D1C bne.b $61d08 */
    r->d[0] = 0x00010008u;                                         /* 0x061D1E move.l #$10008,d0 */
    r->d[4] = 0x01u;                                               /* 0x061D24 moveq #$1,d4 */
    push_long(m, r, 0x00061D2Cu);                                  /* 0x061D26 jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
    r->d[0] = 0x00020009u;                                         /* 0x061D2C move.l #$20009,d0 */
    r->d[4] = 0x01u;                                               /* 0x061D32 moveq #$1,d4 */
    push_long(m, r, 0x00061D3Au);                                  /* 0x061D34 jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0xFF10u);                          /* 0x061D3A move.w #$ff10,d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                          /* 0x061D3E move.w #$3,d1 */
    push_long(m, r, 0x00061D48u);                                  /* 0x061D42 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_061D48:
    return yield_0618F6(m, r, 0x0001u, 0x00061D50u);               /* 0x061D48..0x061D4C move.w #$1,-(a7) ; jsr $a86 */
L_061D50:
    r->a[7] += 2u;                                                 /* 0x061D50 addq.l #$2,a7 */
L_061D52:
    push_long(m, r, 0x00061D56u);                                  /* 0x061D52 jsr $61e14(pc) */
    if (Kk_061E14(m, r) < 0) return -1;
    push_long(m, r, 0x00061D5Au);                                  /* 0x061D56 jsr $61e3c(pc) */
    if (Kk_061E3C(m, r) < 0) return -1;
    return yield_0618F6(m, r, 0x0001u, 0x00061D62u);               /* 0x061D5A..0x061D5E move.w #$1,-(a7) ; jsr $a86 */
L_061D62:
    r->a[7] += 2u;                                                 /* 0x061D62 addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], 0x0010u);                          /* 0x061D64 move.w #$10,d0 */
    push_long(m, r, 0x00061D6Eu);                                  /* 0x061D68 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_061D6E:
    if ((int16_t)r->d[0] >= 0) goto L_061D52;                      /* 0x061D6E tst.w d0 ; 0x061D70 bpl.b $61d52 */
    r->d[0] = set_word(r->d[0], 0x0020u);                          /* 0x061D72 move.w #$20,d0 */
L_061D76:
    push_long(m, r, r->d[0]);                                      /* 0x061D76 movem.l d0,-(a7) */
    push_long(m, r, 0x00061D7Eu);                                  /* 0x061D7A jsr $61e14(pc) */
    if (Kk_061E14(m, r) < 0) return -1;
    push_long(m, r, 0x00061D82u);                                  /* 0x061D7E jsr $61e3c(pc) */
    if (Kk_061E3C(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x061D82 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    return yield_0618F6(m, r, 0x0001u, 0x00061D8Eu);               /* 0x061D86..0x061D8A move.w #$1,-(a7) ; jsr $a86 */
L_061D8E:
    r->a[7] += 2u;                                                 /* 0x061D8E addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));         /* 0x061D90 dbra d0,$61d76 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_061D76;
    push_long(m, r, 0x00064104u);                                  /* 0x061D94 move.l #$64104,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x061D9A move.w #$2b,-(a7) */
    push_long(m, r, 0x00061DA2u);                                  /* 0x061D9E jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x061DA2 addq.l #$6,a7 */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x04u)); /* 0x061DA4 bset.b #$2,$67c2(a5) */
L_061DAA:
    push_long(m, r, 0x00061DAEu);                                  /* 0x061DAA jsr $61e14(pc) */
    if (Kk_061E14(m, r) < 0) return -1;
    push_long(m, r, 0x00061DB2u);                                  /* 0x061DAE jsr $61e3c(pc) */
    if (Kk_061E3C(m, r) < 0) return -1;
    return yield_0618F6(m, r, 0x0001u, 0x00061DBAu);               /* 0x061DB2..0x061DB6 move.w #$1,-(a7) ; jsr $a86 */
L_061DBA:
    r->a[7] += 2u;                                                 /* 0x061DBA addq.l #$2,a7 */
    goto L_061DAA;                                                 /* 0x061DBC bra.w $61daa */
}
