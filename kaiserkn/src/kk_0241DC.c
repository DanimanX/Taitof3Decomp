/* ROM 0x0241DC: fighting companion of A2/A3: keep 0x20 beside the fighter, turning and catching up; when thrown (+0x58) fly along the
 * speed table 0x0245CE. Yields inside 0x024688; 0x02418E (state restart) is a segment boundary. */
#include "kk_auto.h"

/* ROM 0x024688: advance the animation record list A4 of object A2, integrate its position, draw it and yield one frame
 * (returns with r->pc = 0x000A86; the task resumes at 0x024748). */
static int sKk_024688(const f3mem_t *m, f3regs_t *r)
{
L_024688:
    wr16(m, r->a[2] + 0x62u, (uint16_t)(rd16(m, r->a[2] + 0x62u) + 0x0001u)); /* 0x024688 addq.w #$1, $62(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x62u));             /* 0x02468C move.w $62(a2), d0 */
L_024690:
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4]));                     /* 0x024690..0x024692 move.w (a4), d1 ; bpl.b $2469e */
    if ((int16_t)r->d[1] >= 0) goto L_02469E;
    r->a[4] = rd32(m, r->a[4] + 0x2u);                                 /* 0x024694 movea.l $2(a4), a4 */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x024698 clr.w $62(a2) */
    goto L_024688;                                                     /* 0x02469C bra.b $24688 */
L_02469E:
    if ((int16_t)r->d[0] <= (int16_t)r->d[1]) goto L_0246B4;           /* 0x02469E..0x0246A0 cmp.w d1, d0 ; ble.b $246b4 */
    if (rd32(m, r->a[4] + 0xCu) == 0u) goto L_0246AE;                  /* 0x0246A2..0x0246A6 tst.l $c(a4) ; beq.b $246ae */
    r->a[4] += 0x1Au;                                                  /* 0x0246A8 lea.l $1a(a4), a4 */
    goto L_024690;                                                     /* 0x0246AC bra.b $24690 */
L_0246AE:
    r->a[4] += 0x10u;                                                  /* 0x0246AE lea.l $10(a4), a4 */
    goto L_024690;                                                     /* 0x0246B2 bra.b $24690 */
L_0246B4:
    r->d[1] = rd32(m, r->a[2] + 0x34u);                                /* 0x0246B4 move.l $34(a2), d1 */
    wr32(m, r->a[2] + 0x4u, rd32(m, r->a[2] + 0x4u) + r->d[1]);        /* 0x0246B8 add.l d1, $4(a2) */
    r->d[1] = rd32(m, r->a[2] + 0x38u);                                /* 0x0246BC move.l $38(a2), d1 */
    wr32(m, r->a[2] + 0x34u, rd32(m, r->a[2] + 0x34u) + r->d[1]);      /* 0x0246C0 add.l d1, $34(a2) */
    r->d[1] = rd32(m, r->a[2] + 0x3Cu);                                /* 0x0246C4 move.l $3c(a2), d1 */
    wr32(m, r->a[2] + 0x8u, rd32(m, r->a[2] + 0x8u) + r->d[1]);        /* 0x0246C8..0x0246CC add.l d1, $8(a2) ; bpl.b $246d2 */
    if ((int32_t)rd32(m, r->a[2] + 0x8u) >= 0) goto L_0246D2;
    wr32(m, r->a[2] + 0x8u, 0u);                                       /* 0x0246CE clr.l $8(a2) */
L_0246D2:
    r->d[1] = rd32(m, r->a[2] + 0x40u);                                /* 0x0246D2 move.l $40(a2), d1 */
    wr32(m, r->a[2] + 0x3Cu, rd32(m, r->a[2] + 0x3Cu) + r->d[1]);      /* 0x0246D6 add.l d1, $3c(a2) */
    if (rd16(m, r->a[2] + 0x14u) != 0x001Du) goto L_024720;            /* 0x0246DA..0x0246E0 cmpi.w #$1d, $14(a2) ; bne.b $24720 */
    if ((int16_t)rd16(m, r->a[2] + 0x58u) <= 3) goto L_024720;         /* 0x0246E2..0x0246E8 cmpi.w #$3, $58(a2) ; ble.b $24720 */
    if (rd8(m, r->a[2] + 0x1u) == 0u) goto L_024720;                   /* 0x0246EA..0x0246EE tst.b $1(a2) ; beq.b $24720 */
    wr16(m, r->a[2] + 0x4Au, rd16(m, r->a[2] + 0x48u));                /* 0x0246F0 move.w $48(a2), $4a(a2) */
    wr16(m, r->a[2] + 0x48u, rd16(m, r->a[2] + 0x46u));                /* 0x0246F6 move.w $46(a2), $48(a2) */
    wr16(m, r->a[2] + 0x46u, rd16(m, r->a[2] + 0x44u));                /* 0x0246FC move.w $44(a2), $46(a2) */
    wr16(m, r->a[2] + 0x44u, rd16(m, r->a[2] + 0x4u));                 /* 0x024702 move.w $4(a2), $44(a2) */
    wr16(m, r->a[2] + 0x2Au, rd16(m, r->a[2] + 0x28u));                /* 0x024708 move.w $28(a2), $2a(a2) */
    wr16(m, r->a[2] + 0x28u, rd16(m, r->a[2] + 0x26u));                /* 0x02470E move.w $26(a2), $28(a2) */
    wr16(m, r->a[2] + 0x26u, rd16(m, r->a[2] + 0x24u));                /* 0x024714 move.w $24(a2), $26(a2) */
    wr16(m, r->a[2] + 0x24u, rd16(m, r->a[2] + 0x8u));                 /* 0x02471A move.w $8(a2), $24(a2) */
L_024720:
    push_long(m, r, 0x00024724u);                                      /* 0x024720 jsr $24780(pc) */
    if (Kk_024780(m, r) < 0) return -1;
    if (rd32(m, r->a[4] + 0xCu) == 0u) goto L_024732;                  /* 0x024724..0x024728 tst.l $c(a4) ; beq.b $24732 */
    r->a[0] = r->a[4];                                                 /* 0x02472A movea.l a4, a0 */
    push_long(m, r, 0x00024732u);                                      /* 0x02472C jsr $3c5cc.l */
    if (Kk_03C5CC(m, r) < 0) return -1;
L_024732:
    if (rd32(m, r->a[4] + 0x8u) == 0u) goto L_024740;                  /* 0x024732..0x024736 tst.l $8(a4) ; beq.b $24740 */
    r->a[0] = r->a[4];                                                 /* 0x024738 movea.l a4, a0 */
    push_long(m, r, 0x00024740u);                                      /* 0x02473A jsr $3c546.l */
    if (Kk_03C546(m, r) < 0) return -1;
L_024740:
    push_word(m, r, 0x0001u);                                          /* 0x024740 move.w #$1, -(a7) */
    push_long(m, r, 0x00024748u);                                      /* 0x024744 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}

/* 0x02449E: turn-around animation (6 frames) when the facings of A2 and A3 differ; yields if it runs */
static int sKk_02449E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint16_t d0w = rd16(m, a2 + 0x0Cu);                           /* 0x02449E move.w $c(a2),d0 */
    uint16_t d1w = rd16(m, a3 + 0x0Cu);                           /* 0x0244A2 move.w $c(a3),d1 */
    d0w ^= d1w;                                                   /* 0x0244A6 eor.w d1,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    if (d0w == 0u) {                                              /* 0x0244A8 beq.b $244e0 */
        r->a[7] += 4u;                                            /* 0x0244E0 rts */
        return 0;
    }

    r->a[4] = 0x00024BCAu;                                        /* 0x0244B8 lea.l $24bca(pc),a4 */
    wr32(m, a2 + 0x34u, 0u);                                      /* 0x0244BC clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                      /* 0x0244C0 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                      /* 0x0244C4 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                      /* 0x0244C8 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                      /* 0x0244CC clr.w $62(a2) */
    r->d[7] = 5u;                                                 /* 0x0244D0 moveq #$5,d7 */
    push_long(m, r, 0x000244D6u);                                 /* 0x0244D2 jsr $24688(pc) */
    return sKk_024688(m, r);
}

/* same, when the facings are equal */
static int sKk_0244AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint16_t d0w = rd16(m, a2 + 0x0Cu);                           /* 0x0244AC move.w $c(a2),d0 */
    uint16_t d1w = rd16(m, a3 + 0x0Cu);                           /* 0x0244B0 move.w $c(a3),d1 */
    d0w ^= d1w;                                                   /* 0x0244B4 eor.w d1,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    if (d0w != 0u) {                                              /* 0x0244B6 bne.b $244e0 */
        r->a[7] += 4u;                                            /* 0x0244E0 rts */
        return 0;
    }

    r->a[4] = 0x00024BCAu;                                        /* 0x0244B8 lea.l $24bca(pc),a4 */
    wr32(m, a2 + 0x34u, 0u);                                      /* 0x0244BC clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                      /* 0x0244C0 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                      /* 0x0244C4 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                      /* 0x0244C8 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                      /* 0x0244CC clr.w $62(a2) */
    r->d[7] = 5u;                                                 /* 0x0244D0 moveq #$5,d7 */
    push_long(m, r, 0x000244D6u);                                 /* 0x0244D2 jsr $24688(pc) */
    return sKk_024688(m, r);
}

int Kk_0241DC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x000241DCu: goto L_0241DC;
    case 0x00024276u: goto L_024276;
    case 0x00024286u: goto L_024286;
    case 0x00024300u: goto L_024300;
    case 0x00024362u: goto L_024362;
    case 0x0002438Cu: goto L_02438C;
    case 0x00024404u: goto L_024404;
    case 0x00024468u: goto L_024468;
    case 0x000244E2u: goto L_0244E2;
    case 0x000245AAu: goto L_0245AA;
    case 0x000245F6u: goto L_0245F6;
    case 0x00024620u: goto L_024620;
    case 0x0002463Eu: goto L_02463E;
    case 0x00024640u: goto L_024640;
    case 0x00024686u: goto L_024686;
    default: return -1;
    }

L_0241DC:
    if (rd16(m, r->a[2] + 0x58u) != 0u) goto L_0244E2; /* 0x0241DC..0x0241E0 tst.w $58(a2) ; bne.w $244e2 */
    if (rd16(m, r->a[3] + 0x58u) == 0x004Au) goto L_024640; /* 0x0241E4..0x0241EA cmpi.w #$4a, $58(a3) ; beq.w $24640 */
    if (rd32(m, r->a[3] + 0x34u) != 0u) goto L_024224;                 /* 0x0241EE..0x0241F2 tst.l $34(a3) ; bne.b $24224 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x4u));              /* 0x0241F4 move.w $4(a2), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[3] + 0x4u));              /* 0x0241F8 move.w $4(a3), d1 */
    if ((rd8(m, r->a[3] + 0xCu) & 0x1u) != 0u) goto L_024206;          /* 0x0241FC..0x024202 btst.b #$0, $c(a3) ; bne.b $24206 */
    { const uint32_t t = r->d[0]; r->d[0] = r->d[1]; r->d[1] = t; }    /* 0x024204 exg.l d0, d1 */
L_024206:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0020u)); /* 0x024206 subi.w #$20, d0 */
    {                                                                  /* 0x02420A..0x024210 sub.w d1, d0 ; blt.w $24380 ; bgt.b $2427a */
        const uint16_t s = (uint16_t)r->d[1], d = (uint16_t)r->d[0];
        r->d[0] = set_word(r->d[0], (uint16_t)(d - s));
        if ((int16_t)d < (int16_t)s) goto L_024380;
        if ((int16_t)d > (int16_t)s) goto L_02427A;
    }
    if (rd8(m, a5 + 0x139Au) == 0x01u) goto L_0245F6; /* 0x024212..0x024218 cmpi.b #$1, $139a(a5) ; beq.w $245f6 */
    wr16(m, r->a[2] + 0xCu, rd16(m, r->a[3] + 0xCu));                  /* 0x02421C move.w $c(a3), $c(a2) */
    goto L_02426E;                                                     /* 0x024222 bra.b $2426e */
L_024224:
    if ((rd8(m, r->a[3] + 0xCu) & 0x1u) == 0u) goto L_02424E;          /* 0x024224..0x02422A btst.b #$0, $c(a3) ; beq.b $2424e */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x4u));              /* 0x02422C move.w $4(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0020u)); /* 0x024230 subi.w #$20, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, r->a[3] + 0x4u))); /* 0x024234..0x024238 sub.w $4(a3), d0 ; bpl.b $24246 */
    if ((int16_t)r->d[0] >= 0) goto L_024246;
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x02423A neg.w d0 */
    if ((int16_t)r->d[0] >= 48) goto L_024380;                         /* 0x02423C..0x024240 cmpi.w #$30, d0 ; bge.w $24380 */
    goto L_02426E;                                                     /* 0x024244 bra.b $2426e */
L_024246:
    if ((int16_t)r->d[0] >= 48) goto L_02427A;                         /* 0x024246..0x02424A cmpi.w #$30, d0 ; bge.b $2427a */
    goto L_02426E;                                                     /* 0x02424C bra.b $2426e */
L_02424E:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x4u));              /* 0x02424E move.w $4(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0020u)); /* 0x024252 subi.w #$20, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, r->a[2] + 0x4u))); /* 0x024256..0x02425A sub.w $4(a2), d0 ; bpl.b $24268 */
    if ((int16_t)r->d[0] >= 0) goto L_024268;
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x02425C neg.w d0 */
    if ((int16_t)r->d[0] >= 48) goto L_024380;                         /* 0x02425E..0x024262 cmpi.w #$30, d0 ; bge.w $24380 */
    goto L_02426E;                                                     /* 0x024266 bra.b $2426e */
L_024268:
    if ((int16_t)r->d[0] >= 48) goto L_02427A;                         /* 0x024268..0x02426C cmpi.w #$30, d0 ; bge.b $2427a */
L_02426E:
    wr16(m, r->a[2] + 0x5Au, 0u);                                      /* 0x02426E clr.w $5a(a2) */
    push_long(m, r, 0x00024276u);                                      /* 0x024272 jsr $24688(pc) */
    if (sKk_024688(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_024276:
    goto L_0241DC;                                                     /* 0x024276 bra.w $241dc */
L_02427A:
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, r->a[3] + 0xCu);        /* 0x02427A move.b $c(a3), d6 */
    push_long(m, r, r->d[6]);                                          /* 0x02427E movem.l d6, -(a7) */
    push_long(m, r, 0x00024286u);                                      /* 0x024282 jsr $2449e(pc) */
    if (sKk_02449E(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_024286:
    r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x024286 movem.l (a7)+, d6 */
    r->a[4] = 0x00024B84u;                                             /* 0x02428A lea.l $24b84(pc), a4 */
    wr32(m, r->a[2] + 0x34u, 0x00020000u);                             /* 0x02428E move.l #$20000, $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                      /* 0x024296 clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                      /* 0x02429A clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                      /* 0x02429E clr.l $40(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x0242A2 clr.w $62(a2) */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) == 0u) goto L_0242B2;          /* 0x0242A6..0x0242AC btst.b #$0, $c(a2) ; beq.b $242b2 */
    wr32(m, r->a[2] + 0x34u, (uint32_t)(0u - rd32(m, r->a[2] + 0x34u))); /* 0x0242AE neg.l $34(a2) */
L_0242B2:
    if ((r->d[6] & 0x1u) == 0u) goto L_02431E;                         /* 0x0242B2..0x0242B6 btst.b #$0, d6 ; beq.b $2431e */
L_0242B8:
    if (rd16(m, r->a[2] + 0x58u) != 0u) goto L_0244E2; /* 0x0242B8..0x0242BC tst.w $58(a2) ; bne.w $244e2 */
    if ((rd8(m, r->a[3] + 0xCu) & 0x1u) == 0u) goto L_024380;          /* 0x0242C0..0x0242C6 btst.b #$0, $c(a3) ; beq.w $24380 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x4u));              /* 0x0242CA move.w $4(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0020u)); /* 0x0242CE addi.w #$20, d0 */
    if ((int16_t)r->d[0] >= (int16_t)rd16(m, r->a[2] + 0x4u)) goto L_024302; /* 0x0242D2..0x0242D6 cmp.w $4(a2), d0 ; bge.w $24302 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, r->a[2] + 0x4u))); /* 0x0242DA sub.w $4(a2), d0 */
    if ((int16_t)r->d[0] > -64) goto L_0242FC;                         /* 0x0242DE..0x0242E2 cmpi.w #$ffc0, d0 ; bgt.b $242fc */
    if ((int16_t)rd16(m, r->a[2] + 0x34u) < 0) goto L_0242F4;          /* 0x0242E4..0x0242E8 tst.w $34(a2) ; bmi.b $242f4 */
    wr32(m, r->a[2] + 0x34u, 0x00034000u);                             /* 0x0242EA move.l #$34000, $34(a2) */
    goto L_0242FC;                                                     /* 0x0242F2 bra.b $242fc */
L_0242F4:
    wr32(m, r->a[2] + 0x34u, 0xFFFCC000u);                             /* 0x0242F4 move.l #$fffcc000, $34(a2) */
L_0242FC:
    push_long(m, r, 0x00024300u);                                      /* 0x0242FC jsr $24688(pc) */
    if (sKk_024688(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_024300:
    goto L_0242B8;                                                     /* 0x024300 bra.b $242b8 */
L_024302:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, r->a[2] + 0x4u))); /* 0x024302 sub.w $4(a2), d0 */
    if ((int16_t)r->d[0] > 4) goto L_024380;                           /* 0x024306..0x02430A cmpi.w #$4, d0 ; bgt.w $24380 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x4u));              /* 0x02430E move.w $4(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0020u)); /* 0x024312 addi.w #$20, d0 */
    wr16(m, r->a[2] + 0x4u, (uint16_t)r->d[0]);                        /* 0x024316 move.w d0, $4(a2) */
    { r->pc = 0x0002418Eu; return 0; }                                 /* 0x02431A bra.w $2418e */
L_02431E:
    if (rd16(m, r->a[2] + 0x58u) != 0u) goto L_0244E2; /* 0x02431E..0x024322 tst.w $58(a2) ; bne.w $244e2 */
    if ((rd8(m, r->a[3] + 0xCu) & 0x1u) != 0u) goto L_024380;          /* 0x024326..0x02432C btst.b #$0, $c(a3) ; bne.b $24380 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x4u));              /* 0x02432E move.w $4(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0020u)); /* 0x024332 subi.w #$20, d0 */
    if ((int16_t)r->d[0] <= (int16_t)rd16(m, r->a[2] + 0x4u)) goto L_024364; /* 0x024336..0x02433A cmp.w $4(a2), d0 ; ble.b $24364 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, r->a[2] + 0x4u))); /* 0x02433C sub.w $4(a2), d0 */
    if ((int16_t)r->d[0] < 64) goto L_02435E;                          /* 0x024340..0x024344 cmpi.w #$40, d0 ; blt.b $2435e */
    if ((int16_t)rd16(m, r->a[2] + 0x34u) < 0) goto L_024356;          /* 0x024346..0x02434A tst.w $34(a2) ; bmi.b $24356 */
    wr32(m, r->a[2] + 0x34u, 0x00034000u);                             /* 0x02434C move.l #$34000, $34(a2) */
    goto L_02435E;                                                     /* 0x024354 bra.b $2435e */
L_024356:
    wr32(m, r->a[2] + 0x34u, 0xFFFCC000u);                             /* 0x024356 move.l #$fffcc000, $34(a2) */
L_02435E:
    push_long(m, r, 0x00024362u);                                      /* 0x02435E jsr $24688(pc) */
    if (sKk_024688(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_024362:
    goto L_02431E;                                                     /* 0x024362 bra.b $2431e */
L_024364:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, r->a[2] + 0x4u))); /* 0x024364 sub.w $4(a2), d0 */
    if ((int16_t)r->d[0] < -4) goto L_024380;                          /* 0x024368..0x02436C cmpi.w #$fffc, d0 ; blt.w $24380 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x4u));              /* 0x024370 move.w $4(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0020u)); /* 0x024374 subi.w #$20, d0 */
    wr16(m, r->a[2] + 0x4u, (uint16_t)r->d[0]);                        /* 0x024378 move.w d0, $4(a2) */
    { r->pc = 0x0002418Eu; return 0; }                                 /* 0x02437C bra.w $2418e */
L_024380:
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, r->a[3] + 0xCu);        /* 0x024380 move.b $c(a3), d6 */
    push_long(m, r, r->d[6]);                                          /* 0x024384 movem.l d6, -(a7) */
    push_long(m, r, 0x0002438Cu);                                      /* 0x024388 jsr $244ac(pc) */
    if (sKk_0244AC(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_02438C:
    r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x02438C movem.l (a7)+, d6 */
    r->a[4] = 0x00024B84u;                                             /* 0x024390 lea.l $24b84(pc), a4 */
    wr32(m, r->a[2] + 0x34u, 0x00020000u);                             /* 0x024394 move.l #$20000, $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                      /* 0x02439C clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                      /* 0x0243A0 clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                      /* 0x0243A4 clr.l $40(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x0243A8 clr.w $62(a2) */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) == 0u) goto L_0243B8;          /* 0x0243AC..0x0243B2 btst.b #$0, $c(a2) ; beq.b $243b8 */
    wr32(m, r->a[2] + 0x34u, (uint32_t)(0u - rd32(m, r->a[2] + 0x34u))); /* 0x0243B4 neg.l $34(a2) */
L_0243B8:
    if ((r->d[6] & 0x1u) == 0u) goto L_024422;                         /* 0x0243B8..0x0243BC btst.b #$0, d6 ; beq.b $24422 */
L_0243BE:
    if (rd16(m, r->a[2] + 0x58u) != 0u) goto L_0244E2; /* 0x0243BE..0x0243C2 tst.w $58(a2) ; bne.w $244e2 */
    if ((rd8(m, r->a[3] + 0xCu) & 0x1u) == 0u) goto L_024486;          /* 0x0243C6..0x0243CC btst.b #$0, $c(a3) ; beq.w $24486 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x4u));              /* 0x0243D0 move.w $4(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0020u)); /* 0x0243D4 addi.w #$20, d0 */
    if ((int16_t)r->d[0] <= (int16_t)rd16(m, r->a[2] + 0x4u)) goto L_024406; /* 0x0243D8..0x0243DC cmp.w $4(a2), d0 ; ble.b $24406 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, r->a[2] + 0x4u))); /* 0x0243DE sub.w $4(a2), d0 */
    if ((int16_t)r->d[0] < 64) goto L_024400;                          /* 0x0243E2..0x0243E6 cmpi.w #$40, d0 ; blt.b $24400 */
    if ((int16_t)rd16(m, r->a[2] + 0x34u) < 0) goto L_0243F8;          /* 0x0243E8..0x0243EC tst.w $34(a2) ; bmi.b $243f8 */
    wr32(m, r->a[2] + 0x34u, 0x00034000u);                             /* 0x0243EE move.l #$34000, $34(a2) */
    goto L_024400;                                                     /* 0x0243F6 bra.b $24400 */
L_0243F8:
    wr32(m, r->a[2] + 0x34u, 0xFFFCC000u);                             /* 0x0243F8 move.l #$fffcc000, $34(a2) */
L_024400:
    push_long(m, r, 0x00024404u);                                      /* 0x024400 jsr $24688(pc) */
    if (sKk_024688(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_024404:
    goto L_0243BE;                                                     /* 0x024404 bra.b $243be */
L_024406:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, r->a[2] + 0x4u))); /* 0x024406 sub.w $4(a2), d0 */
    if ((int16_t)r->d[0] < -4) goto L_02427A;                          /* 0x02440A..0x02440E cmpi.w #$fffc, d0 ; blt.w $2427a */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x4u));              /* 0x024412 move.w $4(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0020u)); /* 0x024416 addi.w #$20, d0 */
    wr16(m, r->a[2] + 0x4u, (uint16_t)r->d[0]);                        /* 0x02441A move.w d0, $4(a2) */
    { r->pc = 0x0002418Eu; return 0; }                                 /* 0x02441E bra.w $2418e */
L_024422:
    if (rd16(m, r->a[2] + 0x58u) != 0u) goto L_0244E2; /* 0x024422..0x024426 tst.w $58(a2) ; bne.w $244e2 */
    if ((rd8(m, r->a[3] + 0xCu) & 0x1u) != 0u) goto L_024486;          /* 0x02442A..0x024430 btst.b #$0, $c(a3) ; bne.w $24486 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x4u));              /* 0x024434 move.w $4(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0020u)); /* 0x024438 subi.w #$20, d0 */
    if ((int16_t)r->d[0] >= (int16_t)rd16(m, r->a[2] + 0x4u)) goto L_02446A; /* 0x02443C..0x024440 cmp.w $4(a2), d0 ; bge.b $2446a */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, r->a[2] + 0x4u))); /* 0x024442 sub.w $4(a2), d0 */
    if ((int16_t)r->d[0] > -64) goto L_024464;                         /* 0x024446..0x02444A cmpi.w #$ffc0, d0 ; bgt.b $24464 */
    if ((int16_t)rd16(m, r->a[2] + 0x34u) < 0) goto L_02445C;          /* 0x02444C..0x024450 tst.w $34(a2) ; bmi.b $2445c */
    wr32(m, r->a[2] + 0x34u, 0x00034000u);                             /* 0x024452 move.l #$34000, $34(a2) */
    goto L_024464;                                                     /* 0x02445A bra.b $24464 */
L_02445C:
    wr32(m, r->a[2] + 0x34u, 0xFFFCC000u);                             /* 0x02445C move.l #$fffcc000, $34(a2) */
L_024464:
    push_long(m, r, 0x00024468u);                                      /* 0x024464 jsr $24688(pc) */
    if (sKk_024688(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_024468:
    goto L_024422;                                                     /* 0x024468 bra.b $24422 */
L_02446A:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, r->a[2] + 0x4u))); /* 0x02446A sub.w $4(a2), d0 */
    if ((int16_t)r->d[0] > 4) goto L_02427A;                           /* 0x02446E..0x024472 cmpi.w #$4, d0 ; bgt.w $2427a */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x4u));              /* 0x024476 move.w $4(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0020u)); /* 0x02447A subi.w #$20, d0 */
    wr16(m, r->a[2] + 0x4u, (uint16_t)r->d[0]);                        /* 0x02447E move.w d0, $4(a2) */
    { r->pc = 0x0002418Eu; return 0; }                                 /* 0x024482 bra.w $2418e */
L_024486:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x4u));              /* 0x024486 move.w $4(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, r->a[3] + 0x4u))); /* 0x02448A..0x02448E sub.w $4(a3), d0 ; bpl.b $24492 */
    if ((int16_t)r->d[0] >= 0) goto L_024492;
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x024490 neg.w d0 */
L_024492:
    if ((int16_t)r->d[0] <= 32) goto L_024380;                         /* 0x024492..0x024496 cmpi.w #$20, d0 ; ble.w $24380 */
    goto L_02427A;                                                     /* 0x02449A bra.w $2427a */
L_0244E2:
    if (rd16(m, r->a[2] + 0x5Au) != 0u) goto L_0245AC;                 /* 0x0244E2..0x0244E6 tst.w $5a(a2) ; bne.w $245ac */
    wr8(m, r->a[2] + 0x1u, (uint8_t)(rd8(m, r->a[2] + 0x1u) | 0x80u)); /* 0x0244EA bset.b #$7, $1(a2) */
    if (rd16(m, r->a[3] + 0x14u) == 0x0006u) goto L_0244FE;            /* 0x0244F0..0x0244F6 cmpi.w #$6, $14(a3) ; beq.b $244fe */
    wr8(m, r->a[2] + 0x1u, (uint8_t)(rd8(m, r->a[2] + 0x1u) | 0x40u)); /* 0x0244F8 bset.b #$6, $1(a2) */
L_0244FE:
    wr16(m, r->a[2] + 0x5Au, 0x0001u);                                 /* 0x0244FE move.w #$1, $5a(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x58u));             /* 0x024504 move.w $58(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x024508 subq.w #$1, d0 */
    wr16(m, r->a[2] + 0x8u, 0x0001u);                                  /* 0x02450A move.w #$1, $8(a2) */
    wr32(m, r->a[2] + 0x34u, rd32(m, 0x000245CEu + (uint32_t)(int32_t)(int16_t)r->d[0] * 8u)); /* 0x024510 move.l $bc(a16, d0.w * 8), $34(a2) */
    ;                                                                  /* 0x024518 nop  */
    wr32(m, r->a[2] + 0x3Cu, rd32(m, 0x000245D2u + (uint32_t)(int32_t)(int16_t)r->d[0] * 8u)); /* 0x02451A move.l $b6(a16, d0.w * 8), $3c(a2) */
    ;                                                                  /* 0x024522 nop  */
    wr32(m, r->a[2] + 0x38u, 0u);                                      /* 0x024524 clr.l $38(a2) */
    wr32(m, r->a[2] + 0x40u, 0xFFFFE000u);                             /* 0x024528 move.l #$ffffe000, $40(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x024530 clr.w $62(a2) */
    wr16(m, r->a[2] + 0x54u, 0u);                                      /* 0x024534 clr.w $54(a2) */
    wr16(m, r->a[2] + 0xCu, rd16(m, r->a[3] + 0xCu));                  /* 0x024538 move.w $c(a3), $c(a2) */
    wr16(m, r->a[2] + 0x10u, 0x000Fu);                                 /* 0x02453E move.w #$f, $10(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x4u));              /* 0x024544 move.w $4(a3), d0 */
    push_long(m, r, 0x0002454Eu);                                      /* 0x024548..0x02454E jsr $4f858.l ; beq.b $2456e */
    if (Kk_04F858(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_02456E;
    if ((uint16_t)r->d[0] != 0x0001u) goto L_02456E;                   /* 0x024550..0x024554 cmpi.w #$1, d0 ; bne.b $2456e */
    wr16(m, r->a[2] + 0x12u, 0x003Au);                                 /* 0x024556 move.w #$3a, $12(a2) */
    r->a[4] = 0x00024D3Eu;                                             /* 0x02455C lea.l $24d3e(pc), a4 */
    if ((int16_t)rd16(m, r->a[2] + 0x58u) <= 3) goto L_02457E;         /* 0x024560..0x024566 cmpi.w #$3, $58(a2) ; ble.b $2457e */
    r->a[4] = 0x00024F1Eu;                                             /* 0x024568 lea.l $24f1e(pc), a4 */
    goto L_02457E;                                                     /* 0x02456C bra.b $2457e */
L_02456E:
    r->a[4] = 0x00024C00u;                                             /* 0x02456E lea.l $24c00(pc), a4 */
    if ((int16_t)rd16(m, r->a[2] + 0x58u) <= 3) goto L_02457E;         /* 0x024572..0x024578 cmpi.w #$3, $58(a2) ; ble.b $2457e */
    r->a[4] = 0x00024E2Eu;                                             /* 0x02457A lea.l $24e2e(pc), a4 */
L_02457E:
    r->d[7] = 0u;                                                      /* 0x02457E moveq #$0, d7 */
    if ((rd8(m, r->a[3] + 0xCu) & 0x1u) == 0u) goto L_02458C;          /* 0x024580..0x024586 btst.b #$0, $c(a3) ; beq.b $2458c */
    wr32(m, r->a[2] + 0x34u, (uint32_t)(0u - rd32(m, r->a[2] + 0x34u))); /* 0x024588 neg.l $34(a2) */
L_02458C:
    if ((uint16_t)r->d[7] != 0u) goto L_0245A0;                        /* 0x02458C..0x02458E tst.w d7 ; bne.b $245a0 */
    if (rd16(m, r->a[2] + 0x54u) == 0u) goto L_0245A0;                 /* 0x024590..0x024594 tst.w $54(a2) ; beq.b $245a0 */
    wr32(m, r->a[2] + 0x34u, 0u);                                      /* 0x024596 clr.l $34(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                      /* 0x02459A clr.l $3c(a2) */
    r->d[7] = 0xFFFFFFFFu;                                             /* 0x02459E moveq #$ff, d7 */
L_0245A0:
    if (rd32(m, r->a[2] + 0x8u) == 0u) goto L_0245AC;                  /* 0x0245A0..0x0245A4 tst.l $8(a2) ; beq.b $245ac */
    push_long(m, r, 0x000245AAu);                                      /* 0x0245A6 jsr $24688(pc) */
    if (sKk_024688(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_0245AA:
    goto L_02458C;                                                     /* 0x0245AA bra.b $2458c */
L_0245AC:
    wr16(m, r->a[2] + 0x12u, 0x0010u);                                 /* 0x0245AC move.w #$10, $12(a2) */
    if ((rd8(m, r->a[2] + 0x1u) & 0x40u) == 0u) goto L_0245BE;         /* 0x0245B2..0x0245B8 btst.b #$6, $1(a2) ; beq.b $245be */
    wr16(m, r->a[2] + 0x12u, (uint16_t)(rd16(m, r->a[2] + 0x12u) + 0x0002u)); /* 0x0245BA addq.w #$2, $12(a2) */
L_0245BE:
    wr16(m, r->a[2] + 0x12u, (uint16_t)(rd16(m, r->a[2] + 0x12u) + 0x0004u)); /* 0x0245BE addq.w #$4, $12(a2) */
    wr8(m, r->a[2] + 0x1u, 0u);                                        /* 0x0245C2 clr.b $1(a2) */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0245C6 clr.w $58(a2) */
    { r->pc = 0x0002418Eu; return 0; }                                 /* 0x0245CA bra.w $2418e */
L_0245F6:
    /* DATA 0x0245CE-0x0245F5: 5 (x speed, y speed) long pairs by level, read at 0x024510/0x02451A */
    r->d[0] = set_word(r->d[0], rd16(m, rd32(m, r->a[3] + 0x6Cu) + 0x60u)); /* 0x0245F6 move.w ([$6c, a3], $60), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, r->a[3] + 0x60u))); /* 0x0245FE..0x024602 sub.w $60(a3), d0 ; bpl.b $24622 */
    if ((int16_t)r->d[0] >= 0) goto L_024622;
    r->a[4] = 0x000250C0u;                                             /* 0x024604 lea.l $250c0(pc), a4 */
    wr32(m, r->a[2] + 0x34u, 0u);                                      /* 0x024608 clr.l $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                      /* 0x02460C clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                      /* 0x024610 clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                      /* 0x024614 clr.l $40(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x024618 clr.w $62(a2) */
L_02461C:
    push_long(m, r, 0x00024620u);                                      /* 0x02461C jsr $24688(pc) */
    if (sKk_024688(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_024620:
    goto L_02461C;                                                     /* 0x024620 bra.b $2461c */
L_024622:
    r->a[4] = 0x00025106u;                                             /* 0x024622 lea.l $25106(pc), a4 */
    wr32(m, r->a[2] + 0x34u, 0u);                                      /* 0x024626 clr.l $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                      /* 0x02462A clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                      /* 0x02462E clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                      /* 0x024632 clr.l $40(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x024636 clr.w $62(a2) */
L_02463A:
    push_long(m, r, 0x0002463Eu);                                      /* 0x02463A jsr $24688(pc) */
    if (sKk_024688(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_02463E:
    goto L_02463A;                                                     /* 0x02463E bra.b $2463a */
L_024640:
    r->a[4] = 0x0002515Cu;                                             /* 0x024640 lea.l $2515c(pc), a4 */
    wr16(m, r->a[2] + 0x8u, (uint16_t)(rd16(m, r->a[2] + 0x8u) + 0x0001u)); /* 0x024644 addq.w #$1, $8(a2) */
    wr32(m, r->a[2] + 0x34u, 0x00010000u);                             /* 0x024648 move.l #$10000, $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                      /* 0x024650 clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0x00060000u);                             /* 0x024654 move.l #$60000, $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0xFFFFC000u);                             /* 0x02465C move.l #$ffffc000, $40(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x024664 clr.w $62(a2) */
    wr16(m, r->a[2] + 0xCu, rd16(m, r->a[3] + 0xCu));                  /* 0x024668 move.w $c(a3), $c(a2) */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) goto L_02467A;          /* 0x02466E..0x024674 btst.b #$0, $c(a2) ; bne.b $2467a */
    wr32(m, r->a[2] + 0x34u, (uint32_t)(0u - rd32(m, r->a[2] + 0x34u))); /* 0x024676 neg.l $34(a2) */
L_02467A:
    if (rd32(m, r->a[2] + 0x8u) == 0u) { r->pc = 0x0002418Eu; return 0; } /* 0x02467A..0x02467E tst.l $8(a2) ; beq.w $2418e */
    push_long(m, r, 0x00024686u);                                      /* 0x024682 jsr $24688(pc) */
    if (sKk_024688(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_024686:
    goto L_02467A;                                                     /* 0x024686 bra.b $2467a */
}
