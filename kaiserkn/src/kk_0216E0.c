/* ROM 0x0216E0: energy projectile task: levels 0-2 fly with 0x0220B6 and spawn task 0x40; levels 3 and 4 fly here with two or three
 * sprites turning around the centre (angles +0x44/+0x46/+0x48, drawn by 0x02191C) and spawn task 0x41. */
#include "kk_auto.h"

/* ROM 0x000CFE: deactivate current task slot and exit to scheduler at 0x000A92. */
static int sKk_000CFE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = rd32(m, 0x0040E162u);                            /* 0x000CFE movea.l $40e162.l, a6 */
    wr16(m, a6 - 2u, 0u);                                          /* 0x000D04 clr.w -$2(a6) */
    r->a[6] = a6;
    r->pc = 0x000A92u;                                             /* 0x000D08 bra.w $a92 */
    return 0;
}

int Kk_0216E0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x000216E0u: goto L_0216E0;
    case 0x0002176Cu: goto L_02176C;
    case 0x00021798u: goto L_021798;
    case 0x0002187Eu: goto L_02187E;
    case 0x00021912u: goto L_021912;
    default: return -1;
    }

L_0216E0:
    r->a[2] = rd32(m, r->a[7]);                                        /* 0x0216E0 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[2] + 0x2Cu);                                /* 0x0216E2 movea.l $2c(a2), a3 */
    r->a[4] = 0x00022288u;                                             /* 0x0216E6 lea.l $22288(pc), a4 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x4u));              /* 0x0216EA move.w $4(a2), d0 */
    push_long(m, r, 0x000216F4u);                                      /* 0x0216EE..0x0216F4 jsr $4f858.l ; beq.b $21706 */
    if (Kk_04F858(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_021706;
    if ((uint16_t)r->d[0] != 0x0001u) goto L_021706;                   /* 0x0216F6..0x0216FA cmpi.w #$1, d0 ; bne.b $21706 */
    r->a[4] = 0x000222DCu;                                             /* 0x0216FC lea.l $222dc(pc), a4 */
    wr16(m, r->a[2] + 0x12u, 0x003Au);                                 /* 0x021700 move.w #$3a, $12(a2) */
L_021706:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x56u));             /* 0x021706 move.w $56(a2), d0 */
    wr32(m, r->a[2] + 0x34u, rd32(m, 0x0002159Cu + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u)); /* 0x02170A move.l $fe90(a16, d0.w * 4), $34(a2) */
    wr16(m, r->a[2] + 0x16u, 0x0120u);                                 /* 0x021712 move.w #$120, $16(a2) */
    wr16(m, r->a[2] + 0xEu, 0u);                                       /* 0x021718 clr.w $e(a2) */
    r->d[1] = 0x00380000u;                                             /* 0x02171C move.l #$380000, d1 */
    wr32(m, r->a[2] + 0x8u, 0x00380000u);                              /* 0x021722 move.l #$380000, $8(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                      /* 0x02172A clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                      /* 0x02172E clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                      /* 0x021732 clr.l $40(a2) */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x021736 clr.w $58(a2) */
    wr16(m, r->a[2] + 0x1Cu, 0x0010u);                                 /* 0x02173A move.w #$10, $1c(a2) */
    wr16(m, r->a[2] + 0x54u, 0u);                                      /* 0x021740 clr.w $54(a2) */
    wr16(m, r->a[2] + 0x6Au, 0u);                                      /* 0x021744 clr.w $6a(a2) */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) == 0u) goto L_021756;          /* 0x021748..0x02174E btst.b #$0, $c(a2) ; beq.b $21756 */
    wr32(m, r->a[2] + 0x34u, (uint32_t)(0u - rd32(m, r->a[2] + 0x34u))); /* 0x021750 neg.l $34(a2) */
    r->d[1] = (uint32_t)(0u - r->d[1]);                                /* 0x021754 neg.l d1 */
L_021756:
    wr32(m, r->a[2] + 0x4u, rd32(m, r->a[2] + 0x4u) + r->d[1]);        /* 0x021756 add.l d1, $4(a2) */
    if ((int16_t)rd16(m, r->a[2] + 0x56u) >= 3) goto L_0217A2;         /* 0x02175A..0x021760 cmpi.w #$3, $56(a2) ; bge.b $217a2 */
L_021762:
    if (rd16(m, r->a[2] + 0x54u) != 0u) goto L_02176E;                 /* 0x021762..0x021766 tst.w $54(a2) ; bne.b $2176e */
    push_long(m, r, 0x0002176Cu);                                      /* 0x021768 jsr $220b6(pc) */
    r->pc = 0x000220B6u;
    if (Kk_0220B6(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
    if (r->pc == 0x00000CFEu) return sKk_000CFE(m, r);
L_02176C:
    goto L_021762;                                                     /* 0x02176C bra.b $21762 */
L_02176E:
    wr16(m, r->a[2] + 0x12u, 0x0010u);                                 /* 0x02176E move.w #$10, $12(a2) */
    if (rd16(m, r->a[3] + 0x14u) == 0x0006u) goto L_021780;            /* 0x021774..0x02177A cmpi.w #$6, $14(a3) ; beq.b $21780 */
    wr16(m, r->a[2] + 0x12u, (uint16_t)(rd16(m, r->a[2] + 0x12u) + 0x0002u)); /* 0x02177C addq.w #$2, $12(a2) */
L_021780:
    push_long(m, r, r->a[2]);                                          /* 0x021780 move.l a2, -(a7) */
    push_word(m, r, 0x0040u);                                          /* 0x021782 move.w #$40, -(a7) */
    push_long(m, r, 0x0002178Au);                                      /* 0x021786 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x02178A addq.l #$6, a7 */
    push_long(m, r, 0x00021790u);                                      /* 0x02178C jsr $22196(pc) */
    if (Kk_022196(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x021790 move.w #$1, -(a7) */
    push_long(m, r, 0x00021798u);                                      /* 0x021794 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_021798:
    r->a[7] += 2u;                                                     /* 0x021798 addq.l #$2, a7 */
    push_long(m, r, 0x0002179Eu);                                      /* 0x02179A jsr $2218a(pc) */
    if (Kk_02218A(m, r) < 0) return -1;
    push_long(m, r, 0x000217A2u);                                      /* 0x02179E jsr $cfe.w */
    return sKk_000CFE(m, r);
L_0217A2:
    if (rd16(m, r->a[2] + 0x56u) != 0x0003u) goto L_0217CC;            /* 0x0217A2..0x0217A8 cmpi.w #$3, $56(a2) ; bne.b $217cc */
    r->a[4] = 0x00022344u;                                             /* 0x0217AA lea.l $22344(pc), a4 */
    if (rd16(m, r->a[2] + 0x12u) != 0x003Au) goto L_0217BA;            /* 0x0217AE..0x0217B4 cmpi.w #$3a, $12(a2) ; bne.b $217ba */
    r->a[4] = 0x00022398u;                                             /* 0x0217B6 lea.l $22398(pc), a4 */
L_0217BA:
    wr16(m, r->a[2] + 0x4Au, 0xFFFFu);                                 /* 0x0217BA move.w #$ffff, $4a(a2) */
    wr16(m, r->a[2] + 0x44u, 0u);                                      /* 0x0217C0 clr.w $44(a2) */
    wr16(m, r->a[2] + 0x46u, 0x007Fu);                                 /* 0x0217C4 move.w #$7f, $46(a2) */
    goto L_0217F0;                                                     /* 0x0217CA bra.b $217f0 */
L_0217CC:
    r->a[4] = 0x00022400u;                                             /* 0x0217CC lea.l $22400(pc), a4 */
    if (rd16(m, r->a[2] + 0x12u) != 0x003Au) goto L_0217DC;            /* 0x0217D0..0x0217D6 cmpi.w #$3a, $12(a2) ; bne.b $217dc */
    r->a[4] = 0x00022454u;                                             /* 0x0217D8 lea.l $22454(pc), a4 */
L_0217DC:
    wr16(m, r->a[2] + 0x4Au, 0u);                                      /* 0x0217DC clr.w $4a(a2) */
    wr16(m, r->a[2] + 0x44u, 0u);                                      /* 0x0217E0 clr.w $44(a2) */
    wr16(m, r->a[2] + 0x46u, 0x0055u);                                 /* 0x0217E4 move.w #$55, $46(a2) */
    wr16(m, r->a[2] + 0x48u, 0x00AAu);                                 /* 0x0217EA move.w #$aa, $48(a2) */
L_0217F0:
    if (rd16(m, r->a[2] + 0x54u) != 0u) goto L_0218E8;                 /* 0x0217F0..0x0217F4 tst.w $54(a2) ; bne.w $218e8 */
    wr16(m, r->a[2] + 0x62u, (uint16_t)(rd16(m, r->a[2] + 0x62u) + 0x0001u)); /* 0x0217F8 addq.w #$1, $62(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x62u));             /* 0x0217FC move.w $62(a2), d0 */
L_021800:
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4]));                     /* 0x021800..0x021802 move.w (a4), d1 ; bpl.b $2180e */
    if ((int16_t)r->d[1] >= 0) goto L_02180E;
    r->a[4] = rd32(m, r->a[4] + 0x2u);                                 /* 0x021804 movea.l $2(a4), a4 */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x021808 clr.w $62(a2) */
    goto L_0217F0;                                                     /* 0x02180C bra.b $217f0 */
L_02180E:
    if ((int16_t)r->d[0] <= (int16_t)r->d[1]) goto L_021818;           /* 0x02180E..0x021810 cmp.w d1, d0 ; ble.b $21818 */
    r->a[4] += 0x1Au;                                                  /* 0x021812 lea.l $1a(a4), a4 */
    goto L_021800;                                                     /* 0x021816 bra.b $21800 */
L_021818:
    r->d[1] = rd32(m, r->a[2] + 0x34u);                                /* 0x021818 move.l $34(a2), d1 */
    wr32(m, r->a[2] + 0x4u, rd32(m, r->a[2] + 0x4u) + r->d[1]);        /* 0x02181C add.l d1, $4(a2) */
    r->d[1] = 0xFFA00000u;                                             /* 0x021820 move.l #$ffa00000, d1 */
    push_long(m, r, 0x0002182Au);                                      /* 0x021826 jsr $7a12.w */
    if (Kk_007A12(m, r) < 0) return -1;
    if ((r->sr & 0x04u) == 0u) goto L_0218E0;                          /* 0x02182A bne.w $218e0: Z left by 0x007A12 */
    r->d[1] = rd32(m, r->a[2] + 0x38u);                                /* 0x02182E move.l $38(a2), d1 */
    r->d[1] = rd32(m, r->a[2] + 0x3Cu);                                /* 0x021832 move.l $3c(a2), d1 */
    wr32(m, r->a[2] + 0x8u, rd32(m, r->a[2] + 0x8u) + r->d[1]);        /* 0x021836..0x02183A add.l d1, $8(a2) ; bpl.b $21840 */
    if ((int32_t)rd32(m, r->a[2] + 0x8u) >= 0) goto L_021840;
    wr32(m, r->a[2] + 0x8u, 0u);                                       /* 0x02183C clr.l $8(a2) */
L_021840:
    r->d[1] = rd32(m, r->a[2] + 0x40u);                                /* 0x021840 move.l $40(a2), d1 */
    wr32(m, r->a[2] + 0x3Cu, rd32(m, r->a[2] + 0x3Cu) + r->d[1]);      /* 0x021844 add.l d1, $3c(a2) */
L_021848:
    r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 0x44u));             /* 0x021848 move.w $44(a2), d2 */
    push_long(m, r, 0x00021850u);                                      /* 0x02184C jsr $2191c(pc) */
    if (Kk_02191C(m, r) < 0) return -1;
    r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 0x46u));             /* 0x021850 move.w $46(a2), d2 */
    push_long(m, r, 0x00021858u);                                      /* 0x021854 jsr $2191c(pc) */
    if (Kk_02191C(m, r) < 0) return -1;
    if (rd16(m, r->a[2] + 0x4Au) != 0u) goto L_021866;                 /* 0x021858..0x02185C tst.w $4a(a2) ; bne.b $21866 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 0x48u));             /* 0x02185E move.w $48(a2), d2 */
    push_long(m, r, 0x00021866u);                                      /* 0x021862 jsr $2191c(pc) */
    if (Kk_02191C(m, r) < 0) return -1;
L_021866:
    r->a[0] = r->a[4];                                                 /* 0x021866 movea.l a4, a0 */
    push_long(m, r, 0x0002186Eu);                                      /* 0x021868 jsr $3c5cc.l */
    if (Kk_03C5CC(m, r) < 0) return -1;
    r->a[0] = r->a[4];                                                 /* 0x02186E movea.l a4, a0 */
    push_long(m, r, 0x00021876u);                                      /* 0x021870 jsr $3c546.l */
    if (Kk_03C546(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x021876 move.w #$1, -(a7) */
    push_long(m, r, 0x0002187Eu);                                      /* 0x02187A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_02187E:
    r->a[7] += 2u;                                                     /* 0x02187E addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x13A9u) & 0x1u) != 0u) goto L_021848;            /* 0x021880..0x021886 btst.b #$0, $13a9(a5) ; bne.b $21848 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) == 0u) goto L_0218B8;          /* 0x021888..0x02188E btst.b #$0, $c(a2) ; beq.b $218b8 */
    wr16(m, r->a[2] + 0x44u, (uint16_t)(rd16(m, r->a[2] + 0x44u) + 0x0010u)); /* 0x021890 addi.w #$10, $44(a2) */
    wr16(m, r->a[2] + 0x46u, (uint16_t)(rd16(m, r->a[2] + 0x46u) + 0x0010u)); /* 0x021896 addi.w #$10, $46(a2) */
    wr16(m, r->a[2] + 0x48u, (uint16_t)(rd16(m, r->a[2] + 0x48u) + 0x0010u)); /* 0x02189C addi.w #$10, $48(a2) */
    wr16(m, r->a[2] + 0x44u, (uint16_t)(rd16(m, r->a[2] + 0x44u) & 0x00FFu)); /* 0x0218A2 andi.w #$ff, $44(a2) */
    wr16(m, r->a[2] + 0x46u, (uint16_t)(rd16(m, r->a[2] + 0x46u) & 0x00FFu)); /* 0x0218A8 andi.w #$ff, $46(a2) */
    wr16(m, r->a[2] + 0x48u, (uint16_t)(rd16(m, r->a[2] + 0x48u) & 0x00FFu)); /* 0x0218AE andi.w #$ff, $48(a2) */
    goto L_0217F0;                                                     /* 0x0218B4 bra.w $217f0 */
L_0218B8:
    wr16(m, r->a[2] + 0x44u, (uint16_t)(rd16(m, r->a[2] + 0x44u) - 0x0010u)); /* 0x0218B8 subi.w #$10, $44(a2) */
    wr16(m, r->a[2] + 0x46u, (uint16_t)(rd16(m, r->a[2] + 0x46u) - 0x0010u)); /* 0x0218BE subi.w #$10, $46(a2) */
    wr16(m, r->a[2] + 0x48u, (uint16_t)(rd16(m, r->a[2] + 0x48u) - 0x0010u)); /* 0x0218C4 subi.w #$10, $48(a2) */
    wr16(m, r->a[2] + 0x44u, (uint16_t)(rd16(m, r->a[2] + 0x44u) & 0x00FFu)); /* 0x0218CA andi.w #$ff, $44(a2) */
    wr16(m, r->a[2] + 0x46u, (uint16_t)(rd16(m, r->a[2] + 0x46u) & 0x00FFu)); /* 0x0218D0 andi.w #$ff, $46(a2) */
    wr16(m, r->a[2] + 0x48u, (uint16_t)(rd16(m, r->a[2] + 0x48u) & 0x00FFu)); /* 0x0218D6 andi.w #$ff, $48(a2) */
    goto L_0217F0;                                                     /* 0x0218DC bra.w $217f0 */
L_0218E0:
    push_long(m, r, 0x000218E4u);                                      /* 0x0218E0 jsr $2218a(pc) */
    if (Kk_02218A(m, r) < 0) return -1;
    push_long(m, r, 0x000218E8u);                                      /* 0x0218E4 jsr $cfe.w */
    return sKk_000CFE(m, r);
L_0218E8:
    wr16(m, r->a[2] + 0x12u, 0x0010u);                                 /* 0x0218E8 move.w #$10, $12(a2) */
    if (rd16(m, r->a[3] + 0x14u) == 0x0006u) goto L_0218FA;            /* 0x0218EE..0x0218F4 cmpi.w #$6, $14(a3) ; beq.b $218fa */
    wr16(m, r->a[2] + 0x12u, (uint16_t)(rd16(m, r->a[2] + 0x12u) + 0x0002u)); /* 0x0218F6 addq.w #$2, $12(a2) */
L_0218FA:
    push_long(m, r, r->a[2]);                                          /* 0x0218FA move.l a2, -(a7) */
    push_word(m, r, 0x0041u);                                          /* 0x0218FC move.w #$41, -(a7) */
    push_long(m, r, 0x00021904u);                                      /* 0x021900 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x021904 addq.l #$6, a7 */
    push_long(m, r, 0x0002190Au);                                      /* 0x021906 jsr $22196(pc) */
    if (Kk_022196(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x02190A move.w #$1, -(a7) */
    push_long(m, r, 0x00021912u);                                      /* 0x02190E jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_021912:
    r->a[7] += 2u;                                                     /* 0x021912 addq.l #$2, a7 */
    push_long(m, r, 0x00021918u);                                      /* 0x021914 jsr $2218a(pc) */
    if (Kk_02218A(m, r) < 0) return -1;
    push_long(m, r, 0x0002191Cu);                                      /* 0x021918 jsr $cfe.w */
    return sKk_000CFE(m, r);
}
