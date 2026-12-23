/* ROM 0x060904: ending cutscene 1 task script (texts 0-3): tilemaps/palettes, text writer 0x05C6D8, sprites and scroll, one yield per frame. */
#include "kk_auto.h"

static int yield_060904(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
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

int Kk_060904(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int neg;
    switch (r->pc) {
    case 0x060904u: goto L_060904;
    case 0x06092Eu: goto L_06092E;
    case 0x060970u: goto L_060970;
    case 0x06099Cu: goto L_06099C;
    case 0x0609AAu: goto L_0609AA;
    case 0x0609B0u: goto L_0609B0;
    case 0x0609E2u: goto L_0609E2;
    case 0x060A0Cu: goto L_060A0C;
    case 0x060A2Eu: goto L_060A2E;
    case 0x060A46u: goto L_060A46;
    case 0x060A4Cu: goto L_060A4C;
    case 0x060A64u: goto L_060A64;
    case 0x060AF8u: goto L_060AF8;
    case 0x060B6Au: goto L_060B6A;
    case 0x060B7Cu: goto L_060B7C;
    case 0x060B9Au: goto L_060B9A;
    case 0x060BE2u: goto L_060BE2;
    case 0x060BF4u: goto L_060BF4;
    case 0x060C18u: goto L_060C18;
    case 0x06094Eu: goto L_06094E;
    case 0x060984u: goto L_060984;
    case 0x0609BEu: goto L_0609BE;
    case 0x0609C8u: goto L_0609C8;
    case 0x060A18u: goto L_060A18;
    case 0x060A3Au: goto L_060A3A;
    case 0x060B1Eu: goto L_060B1E;
    case 0x060B3Au: goto L_060B3A;
    case 0x060BB2u: goto L_060BB2;
    case 0x060BBCu: goto L_060BBC;
    default:
        return -1;
    }

L_060904:
    r->d[0] = set_word(r->d[0], 0x1245u);                          /* 0x060904 move.w #$1245,d0 */
    push_long(m, r, 0x0006090Eu);                                  /* 0x060908 jsr $48196.l */
    if (sKk_048196(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x0003u);                          /* 0x06090E move.w #$3,d0 */
    push_long(m, r, 0x00060918u);                                  /* 0x060912 jsr $5fd28.l */
    if (Kk_05FD28(m, r) != 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x30E0u);                          /* 0x060918 move.w #$30e0,d0 */
    push_long(m, r, 0x00060922u);                                  /* 0x06091C jsr $4817c.l */
    if (Kk_04817C(m, r) != 0)
        return -1;

    push_long(m, r, 0x00060926u);                                  /* 0x060922 jsr $63fde(pc) */
    if (Kk_063FDE(m, r) != 0)
        return -1;

    return yield_060904(m, r, 0x0003u, 0x0006092Eu);               /* 0x060926..0x06092A */

L_06092E:
    r->a[7] += 2u;                                                 /* 0x06092E addq.l #$2,a7 */
    r->a[0] = 0x0006524Eu;                                         /* 0x060930 lea.l $6524e.l,a0 */
    r->d[0] = set_word(r->d[0], 0x0000u);                          /* 0x060936 move.w #$0,d0 */
    push_long(m, r, 0x00060940u);                                  /* 0x06093A jsr $65640.l */
    if (Kk_065640(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0xFF00u);                          /* 0x060940 move.w #$ff00,d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                          /* 0x060944 move.w #$3,d1 */
    push_long(m, r, 0x0006094Eu);                                  /* 0x060948 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_06094E:
    wr16(m, a5 + 0x677Eu, 0x0000u);                                /* 0x06094E move.w #$0,$677e(a5) */
    wr16(m, a5 + 0x6782u, 0x0000u);                                /* 0x060954 move.w #$0,$6782(a5) */
    r->d[0] = 0x00u;                                               /* 0x06095A moveq #$0,d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x06095C move.b #$ff,d1 */
    r->d[4] = 0x00u;                                               /* 0x060960 moveq #$0,d4 */
    push_long(m, r, 0x00060968u);                                  /* 0x060962 jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
L_060968:
    return yield_060904(m, r, 0x0001u, 0x00060970u);               /* 0x060968..0x06096C move.w #$1,-(a7) ; jsr $a86 */
L_060970:
    r->a[7] += 2u;                                                 /* 0x060970 addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x40u) != 0u) goto L_060968;       /* 0x060972 btst.b #$6,$67c2(a5) ; 0x060978 bne.b $60968 */
L_06097A:
    r->d[0] = set_word(r->d[0], 0x0000u);                          /* 0x06097A move.w #$0,d0 */
    push_long(m, r, 0x00060984u);                                  /* 0x06097E jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_060984:
    if ((int16_t)r->d[0] < 0) goto L_0609A2;                       /* 0x060984 tst.w d0 ; 0x060986 bmi.w $609a2 */
    r->d[0] = 0x00u;                                               /* 0x06098A moveq #$0,d0 */
    r->d[4] = 0x00u;                                               /* 0x06098C moveq #$0,d4 */
    push_long(m, r, 0x00060994u);                                  /* 0x06098E jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) return -1;
    return yield_060904(m, r, 0x0001u, 0x0006099Cu);               /* 0x060994..0x060998 move.w #$1,-(a7) ; jsr $a86 */
L_06099C:
    r->a[7] += 2u;                                                 /* 0x06099C addq.l #$2,a7 */
    goto L_06097A;                                                 /* 0x06099E bra.w $6097a */
L_0609A2:
    return yield_060904(m, r, 0x0040u, 0x000609AAu);               /* 0x0609A2..0x0609A6 move.w #$40,-(a7) ; jsr $a86 */
L_0609AA:
    r->a[7] += 2u;                                                 /* 0x0609AA addq.l #$2,a7 */
    push_long(m, r, 0x000609B0u);                                  /* 0x0609AC jsr $64248(pc) : yields inside */
    r->pc = 0x00064248u;
    return Kk_064248(m, r);
L_0609B0:                                                    /* after 0x064248 returns */
    r->d[0] = set_word(r->d[0], 0xFF01u);                          /* 0x0609B0 move.w #$ff01,d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                          /* 0x0609B4 move.w #$3,d1 */
    push_long(m, r, 0x000609BEu);                                  /* 0x0609B8 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_0609BE:
    r->d[0] = set_word(r->d[0], 0x0001u);                          /* 0x0609BE move.w #$1,d0 */
    push_long(m, r, 0x000609C8u);                                  /* 0x0609C2 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_0609C8:
    if ((uint8_t)r->d[0] == 0xF0u) goto L_0609E8;                  /* 0x0609C8 cmpi.b #$f0,d0 ; 0x0609CC beq.w $609e8 */
    r->d[0] = 0x00u;                                               /* 0x0609D0 moveq #$0,d0 */
    r->d[4] = 0x00u;                                               /* 0x0609D2 moveq #$0,d4 */
    push_long(m, r, 0x000609DAu);                                  /* 0x0609D4 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) return -1;
    return yield_060904(m, r, 0x0001u, 0x000609E2u);               /* 0x0609DA..0x0609DE move.w #$1,-(a7) ; jsr $a86 */
L_0609E2:
    r->a[7] += 2u;                                                 /* 0x0609E2 addq.l #$2,a7 */
    goto L_0609BE;                                                 /* 0x0609E4 bra.w $609be */
L_0609E8:
    r->d[3] = 0x040000FEu;                                         /* 0x0609E8 move.l #$40000fe,d3 */
    r->d[2] = 0x80000080u;                                         /* 0x0609EE move.l #$80000080,d2 */
    r->d[1] = 0x0070009Au;                                         /* 0x0609F4 move.l #$70009a,d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x40u;                     /* 0x0609FA move.b #$40,d0 */
    push_long(m, r, 0x00060A04u);                                  /* 0x0609FE jsr $5daaa.l */
    if (Kk_05DAAA(m, r) < 0) return -1;
L_060A04:
    return yield_060904(m, r, 0x0001u, 0x00060A0Cu);               /* 0x060A04..0x060A08 move.w #$1,-(a7) ; jsr $a86 */
L_060A0C:
    r->a[7] += 2u;                                                 /* 0x060A0C addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], 0x0001u);                          /* 0x060A0E move.w #$1,d0 */
    push_long(m, r, 0x00060A18u);                                  /* 0x060A12 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_060A18:
    r->d[2] = 0x00000080u;                                         /* 0x060A18 move.l #$80,d2 */
    neg = (int32_t)rd32(m, rd32(m, 0x0005DB62u + ((r->d[2] >> 16) & 3u) * 4u)) < 0;
    push_long(m, r, 0x00060A24u);                                  /* 0x060A1E jsr $5daaa.l */
    if (Kk_05DAAA(m, r) < 0) return -1;
    neg |= (uint16_t)r->d[0] == 0xFFFFu;
    if (!neg) goto L_060A04;                                       /* 0x060A24 bpl.b $60a04 (N left by the callee) */
L_060A26:
    return yield_060904(m, r, 0x0001u, 0x00060A2Eu);               /* 0x060A26..0x060A2A move.w #$1,-(a7) ; jsr $a86 */
L_060A2E:
    r->a[7] += 2u;                                                 /* 0x060A2E addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], 0x0001u);                          /* 0x060A30 move.w #$1,d0 */
    push_long(m, r, 0x00060A3Au);                                  /* 0x060A34 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_060A3A:
    if ((int16_t)r->d[0] >= 0) goto L_060A26;                      /* 0x060A3A tst.w d0 ; 0x060A3C bpl.b $60a26 */
    return yield_060904(m, r, 0x0048u, 0x00060A46u);               /* 0x060A3E..0x060A42 move.w #$48,-(a7) ; jsr $a86 */
L_060A46:
    r->a[7] += 2u;                                                 /* 0x060A46 addq.l #$2,a7 */
    push_long(m, r, 0x00060A4Cu);                                  /* 0x060A48 jsr $64248(pc) : yields inside */
    r->pc = 0x00064248u;
    return Kk_064248(m, r);
L_060A4C:                                                    /* after 0x064248 returns */
    push_long(m, r, 0x00064074u);                                  /* 0x060A4C move.l #$64074,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x060A52 move.w #$2b,-(a7) */
    push_long(m, r, 0x00060A5Au);                                  /* 0x060A56 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x060A5A addq.l #$6,a7 */
L_060A5C:
    return yield_060904(m, r, 0x0001u, 0x00060A64u);               /* 0x060A5C..0x060A60 move.w #$1,-(a7) ; jsr $a86 */
L_060A64:
    r->a[7] += 2u;                                                 /* 0x060A64 addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_060A5C;       /* 0x060A66 btst.b #$5,$67c2(a5) ; 0x060A6C bne.b $60a5c */
    r->d[4] = 0x00000080u;                                         /* 0x060A6E move.l #$80,d4 */
    push_long(m, r, 0x00060A7Au);                                  /* 0x060A74 jsr $48246.l */
    if (sKk_048246(m, r) < 0) return -1;
    wr32(m, a5 - 0x7EE4u, 0x00000000u);                            /* 0x060A7A move.l #$0,-$7ee4(a5) */
    wr32(m, a5 - 0x7EECu, 0x00000000u);                            /* 0x060A82 move.l #$0,-$7eec(a5) */
    r->a[0] = 0x0006524Eu;                                         /* 0x060A8A lea.l $6524e.l,a0 */
    r->d[0] = set_word(r->d[0], 0x0002u);                          /* 0x060A90 move.w #$2,d0 */
    push_long(m, r, 0x00060A9Au);                                  /* 0x060A94 jsr $65640.l */
    if (Kk_065640(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x8003u);                          /* 0x060A9A move.w #$8003,d0 */
    push_long(m, r, 0x00060AA4u);                                  /* 0x060A9E jsr $65640.l */
    if (Kk_065640(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x0001u);                          /* 0x060AA4 move.w #$1,d0 */
    push_long(m, r, 0x00060AAEu);                                  /* 0x060AA8 jsr $65640.l */
    if (Kk_065640(m, r) < 0) return -1;
    r->d[0] = 0x00010002u;                                         /* 0x060AAE move.l #$10002,d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x00u;                     /* 0x060AB4 move.b #$0,d1 */
    r->d[4] = 0x00u;                                               /* 0x060AB8 moveq #$0,d4 */
    push_long(m, r, 0x00060AC0u);                                  /* 0x060ABA jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
    wr32(m, a5 + 0x67BAu, 0x00000000u);                            /* 0x060AC0 move.l #$0,$67ba(a5) */
    wr32(m, a5 + 0x67BEu, 0x00000001u);                            /* 0x060AC8 move.l #$1,$67be(a5) */
    push_long(m, r, 0x00064050u);                                  /* 0x060AD0 move.l #$64050,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x060AD6 move.w #$2b,-(a7) */
    push_long(m, r, 0x00060ADEu);                                  /* 0x060ADA jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x060ADE addq.l #$6,a7 */
L_060AE0:
    push_long(m, r, 0x00060AE4u);                                  /* 0x060AE0 jsr $60cd0(pc) */
    if (Kk_060CD0(m, r) < 0) return -1;
    r->d[2] = rd32(m, a5 + 0x67BEu);                               /* 0x060AE4 move.l $67be(a5),d2 */
    wr16(m, a5 + 0x677Eu, (uint16_t)r->d[2]);                      /* 0x060AE8 move.w d2,$677e(a5) */
    push_long(m, r, 0x00060AF0u);                                  /* 0x060AEC jsr $60c72(pc) */
    if (Kk_060C72(m, r) < 0) return -1;
    return yield_060904(m, r, 0x0001u, 0x00060AF8u);               /* 0x060AF0..0x060AF4 move.w #$1,-(a7) ; jsr $a86 */
L_060AF8:
    r->a[7] += 2u;                                                 /* 0x060AF8 addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_060AE0;       /* 0x060AFA btst.b #$5,$67c2(a5) ; 0x060B00 bne.b $60ae0 */
    r->d[0] = 0x01u;                                               /* 0x060B02 moveq #$1,d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x060B04 move.b #$ff,d1 */
    r->d[4] = 0x00u;                                               /* 0x060B08 moveq #$0,d4 */
    push_long(m, r, 0x00060B10u);                                  /* 0x060B0A jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0xFF02u);                          /* 0x060B10 move.w #$ff02,d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                          /* 0x060B14 move.w #$3,d1 */
    push_long(m, r, 0x00060B1Eu);                                  /* 0x060B18 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_060B1E:
    r->d[1] = 0x00u;                                               /* 0x060B1E moveq #$0,d1 */
    push_long(m, r, 0x00060C46u);                                  /* 0x060B20 move.l #$60c46,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x060B26 move.w #$2b,-(a7) */
    push_long(m, r, 0x00060B2Eu);                                  /* 0x060B2A jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x060B2E addq.l #$6,a7 */
L_060B30:
    r->d[0] = set_word(r->d[0], 0x0002u);                          /* 0x060B30 move.w #$2,d0 */
    push_long(m, r, 0x00060B3Au);                                  /* 0x060B34 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_060B3A:
    if ((int16_t)r->d[0] < 0) goto L_060B70;                       /* 0x060B3A tst.w d0 ; 0x060B3C bmi.w $60b70 */
    if ((uint8_t)r->d[0] == 0xF0u) goto L_060C1E;                  /* 0x060B40 cmpi.b #$f0,d0 ; 0x060B44 beq.w $60c1e */
L_060B48:
    push_long(m, r, r->d[1]);                                      /* 0x060B48 movem.l d0-d1,-(a7) */
    push_long(m, r, r->d[0]);
    wr16(m, a5 + 0x677Eu, 0x0000u);                                /* 0x060B4C move.w #$0,$677e(a5) */
    wr16(m, a5 + 0x6782u, 0x0000u);                                /* 0x060B52 move.w #$0,$6782(a5) */
    push_long(m, r, 0x00060B5Eu);                                  /* 0x060B58 jsr $60c8e.l */
    if (Kk_060C8E(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x060B5E movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    return yield_060904(m, r, 0x0001u, 0x00060B6Au);               /* 0x060B62..0x060B66 move.w #$1,-(a7) ; jsr $a86 */
L_060B6A:
    r->a[7] += 2u;                                                 /* 0x060B6A addq.l #$2,a7 */
    goto L_060B30;                                                 /* 0x060B6C bra.w $60b30 */
L_060B70:
    r->d[0] = set_word(r->d[0], 0x0040u);                          /* 0x060B70 move.w #$40,d0 */
L_060B74:
    return yield_060904(m, r, 0x0001u, 0x00060B7Cu);               /* 0x060B74..0x060B78 move.w #$1,-(a7) ; jsr $a86 */
L_060B7C:
    r->a[7] += 2u;                                                 /* 0x060B7C addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));         /* 0x060B7E dbra d0,$60b74 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_060B74;
    push_long(m, r, 0x00064104u);                                  /* 0x060B82 move.l #$64104,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x060B88 move.w #$2b,-(a7) */
    push_long(m, r, 0x00060B90u);                                  /* 0x060B8C jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x060B90 addq.l #$6,a7 */
L_060B92:
    return yield_060904(m, r, 0x0001u, 0x00060B9Au);               /* 0x060B92..0x060B96 move.w #$1,-(a7) ; jsr $a86 */
L_060B9A:
    r->a[7] += 2u;                                                 /* 0x060B9A addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_060B92;       /* 0x060B9C btst.b #$5,$67c2(a5) ; 0x060BA2 bne.b $60b92 */
    r->d[0] = set_word(r->d[0], 0xFF03u);                          /* 0x060BA4 move.w #$ff03,d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                          /* 0x060BA8 move.w #$3,d1 */
    push_long(m, r, 0x00060BB2u);                                  /* 0x060BAC jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_060BB2:
    r->d[0] = set_word(r->d[0], 0x0003u);                          /* 0x060BB2 move.w #$3,d0 */
    push_long(m, r, 0x00060BBCu);                                  /* 0x060BB6 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_060BBC:
    if ((int16_t)r->d[0] < 0) goto L_060BE8;                       /* 0x060BBC tst.w d0 ; 0x060BBE bmi.w $60be8 */
    if ((uint16_t)r->d[0] == 0x00F0u) goto L_060C1E;               /* 0x060BC2 cmpi.w #$f0,d0 ; 0x060BC6 beq.w $60c1e */
    wr16(m, a5 + 0x677Eu, 0x0000u);                                /* 0x060BCA move.w #$0,$677e(a5) */
    wr16(m, a5 + 0x6782u, 0x0000u);                                /* 0x060BD0 move.w #$0,$6782(a5) */
    push_long(m, r, 0x00060BDAu);                                  /* 0x060BD6 jsr $60c8e(pc) */
    if (Kk_060C8E(m, r) < 0) return -1;
    return yield_060904(m, r, 0x0001u, 0x00060BE2u);               /* 0x060BDA..0x060BDE move.w #$1,-(a7) ; jsr $a86 */
L_060BE2:
    r->a[7] += 2u;                                                 /* 0x060BE2 addq.l #$2,a7 */
    goto L_060BB2;                                                 /* 0x060BE4 bra.w $60bb2 */
L_060BE8:
    r->d[0] = set_word(r->d[0], 0x0024u);                          /* 0x060BE8 move.w #$24,d0 */
L_060BEC:
    return yield_060904(m, r, 0x0001u, 0x00060BF4u);               /* 0x060BEC..0x060BF0 move.w #$1,-(a7) ; jsr $a86 */
L_060BF4:
    r->a[7] += 2u;                                                 /* 0x060BF4 addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));         /* 0x060BF6 dbra d0,$60bec */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_060BEC;
    push_long(m, r, 0x00064104u);                                  /* 0x060BFA move.l #$64104,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x060C00 move.w #$2b,-(a7) */
    push_long(m, r, 0x00060C08u);                                  /* 0x060C04 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x060C08 addq.l #$6,a7 */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x04u)); /* 0x060C0A bset.b #$2,$67c2(a5) */
L_060C10:
    return yield_060904(m, r, 0x0001u, 0x00060C18u);               /* 0x060C10..0x060C14 move.w #$1,-(a7) ; jsr $a86 */
L_060C18:
    r->a[7] += 2u;                                                 /* 0x060C18 addq.l #$2,a7 */
    goto L_060C10;                                                 /* 0x060C1A bra.w $60c10 */
L_060C1E:
    push_long(m, r, r->a[3]);                                      /* 0x060C1E movem.l d0-d6/a0-a3,-(a7) */
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    r->d[0] = 0x0620001Fu;                                         /* 0x060C22 move.l #$620001f,d0 */
    r->d[1] = 0xFF020018u;                                         /* 0x060C28 move.l #$ff020018,d1 */
    r->a[0] = 0x000A2000u;                                         /* 0x060C2E lea.l $a2000.l,a0 */
    r->a[0] += 0x00000C40u;                                        /* 0x060C34 adda.w #$c40,a0 */
    push_long(m, r, 0x00060C3Eu);                                  /* 0x060C38 jsr $28aa.l */
    if (Kk_0028AA(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x060C3E movem.l (a7)+,d0-d6/a0-a3 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->d[6] = rd32(m, r->a[7] + 24u);
    r->a[0] = rd32(m, r->a[7] + 28u);
    r->a[1] = rd32(m, r->a[7] + 32u);
    r->a[2] = rd32(m, r->a[7] + 36u);
    r->a[3] = rd32(m, r->a[7] + 40u);
    r->a[7] += 44u;
    goto L_060B48;                                                 /* 0x060C42 bra.w $60b48 */
}
