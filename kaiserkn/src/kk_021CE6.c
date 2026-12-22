/* ROM 0x021CE6: task of a held or thrown fighter effect on the object A2: runs the animation of level +0x56 with 0x0220B6 and starts two
 * tasks of 0x4C at x-0x20/x+0x20 per loop, until the companion A3 stops; level 5 has its own drawing (0x021E72). */
#include "kk_auto.h"

/* ROM 0x000DCE: add 0xC0 to D0.b (90-degree phase shift) and fall through to Kk_000DD2. */
static int sub_000DCE(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] + 0xC0u);    /* 0x000DCE addi.b #$c0, d0 */
    return Kk_000DD2(m, r);
}

/* ROM 0x021E72: next frame of the animation A4 (0x1A bytes each: last frame number.w, or a negative word and the next list), drawn
 * with the swing cos(D0)/1024 of the phase +0x44 or +0x46. */
static int sub_021E72(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x62u, (uint16_t)(rd16(m, r->a[2] + 0x62u) + 0x0001u)); /* 0x021E72 addq.w #$1, $62(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x62u));             /* 0x021E76 move.w $62(a2), d0 */
L_021E7A:
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4]));                     /* 0x021E7A..0x021E7C move.w (a4), d1 ; bpl.b $21e8a */
    if ((int16_t)r->d[1] >= 0) goto L_021E8A;
    r->a[4] = rd32(m, r->a[4] + 0x2u);                                 /* 0x021E7E movea.l $2(a4), a4 */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x021E82 clr.w $62(a2) */
    r->d[0] = 0u;                                                      /* 0x021E86 moveq #$0, d0 */
    goto L_021E7A;                                                     /* 0x021E88 bra.b $21e7a */
L_021E8A:
    if ((int16_t)r->d[0] <= (int16_t)r->d[1]) goto L_021E94;           /* 0x021E8A..0x021E8C cmp.w d1, d0 ; ble.b $21e94 */
    r->a[4] += 0x1Au;                                                  /* 0x021E8E lea.l $1a(a4), a4 */
    goto L_021E7A;                                                     /* 0x021E92 bra.b $21e7a */
L_021E94:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x44u));             /* 0x021E94 move.w $44(a2), d0 */
    if ((rd8(m, r->a[2] + 0x62u) & 0x2u) == 0u) goto L_021EA4;         /* 0x021E98..0x021E9E btst.b #$1, $62(a2) ; beq.b $21ea4 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x46u));             /* 0x021EA0 move.w $46(a2), d0 */
L_021EA4:
    push_long(m, r, 0x00021EA8u);                                      /* 0x021EA4 jsr $dce.w */
    if (sub_000DCE(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)r->d[0] >> 8));    /* 0x021EA8 asr.w #$8, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)r->d[0] >> 2));    /* 0x021EAA asr.w #$2, d0 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]);                    /* 0x021EAC move.w d0, d2 */
    r->d[3] = 0u;                                                      /* 0x021EAE moveq #$0, d3 */
    { r->pc = 0x00022156u; return Kk_022156(m, r); }                   /* 0x021EB0 bra.w $22156 */
}

int Kk_021CE6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00021CE6u: goto L_021CE6;
    case 0x00021D5Eu: goto L_021D5E;
    case 0x00021DBEu: goto L_021DBE;
    case 0x00021E04u: goto L_021E04;
    case 0x00021ECAu: goto L_021ECA;
    case 0x00021EECu: goto L_021EEC;
    default: return -1;
    }

L_021CE6:
    r->a[2] = rd32(m, r->a[7]);                                        /* 0x021CE6 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[2] + 0x2Cu);                                /* 0x021CE8 movea.l $2c(a2), a3 */
    wr16(m, r->a[2] + 0x8u, 0u);                                       /* 0x021CEC clr.w $8(a2) */
    wr32(m, r->a[2] + 0x34u, 0u);                                      /* 0x021CF0 clr.l $34(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                      /* 0x021CF4 clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                      /* 0x021CF8 clr.l $38(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                      /* 0x021CFC clr.l $40(a2) */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x021D00 clr.w $58(a2) */
    wr16(m, r->a[2] + 0x16u, 0x08BFu);                                 /* 0x021D04 move.w #$8bf, $16(a2) */
    wr16(m, r->a[2] + 0x12u, (uint16_t)(rd16(m, r->a[2] + 0x12u) + 0x0004u)); /* 0x021D0A addq.w #$4, $12(a2) */
    wr16(m, r->a[2] + 0xEu, 0u);                                       /* 0x021D0E clr.w $e(a2) */
    wr16(m, r->a[2] + 0x1Cu, 0x0010u);                                 /* 0x021D12 move.w #$10, $1c(a2) */
    wr16(m, r->a[2] + 0x54u, 0u);                                      /* 0x021D18 clr.w $54(a2) */
    wr16(m, r->a[2] + 0x6Au, 0xFFFFu);                                 /* 0x021D1C move.w #$ffff, $6a(a2) */
    r->a[4] = 0x000230B4u;                                             /* 0x021D22 lea.l $230b4(pc), a4 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x56u));             /* 0x021D26 move.w $56(a2), d0 */
    if ((uint16_t)r->d[0] == 0x0005u) goto L_021DC8;                   /* 0x021D2A..0x021D2E cmpi.w #$5, d0 ; beq.w $21dc8 */
L_021D32:
    r->d[7] = set_word(r->d[7], rd16(m, 0x00021600u + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x021D32 move.w $f8cc(a16, d0.w * 2), d7 */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x021D38 clr.w $62(a2) */
L_021D3C:
    if (rd16(m, rd32(m, r->a[3] + 0x6Cu) + 0x1Au) == 0x000Fu) goto L_021D56; /* 0x021D3C..0x021D46 cmpi.w #$f, ([$6c, a3], $1a) ; beq.b $21d56 */
    if (rd16(m, r->a[3] + 0x1Au) != 0u) goto L_021D94;                 /* 0x021D48..0x021D4C tst.w $1a(a3) ; bne.b $21d94 */
    if (rd16(m, r->a[3] + 0x58u) == 0x002Bu) goto L_021D94;            /* 0x021D4E..0x021D54 cmpi.w #$2b, $58(a3) ; beq.b $21d94 */
L_021D56:
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 0x0001u)); /* 0x021D56..0x021D58 subq.w #$1, d7 ; beq.b $21d94 */
    if ((uint16_t)r->d[7] == 0u) goto L_021D94;
    push_long(m, r, 0x00021D5Eu);                                      /* 0x021D5A jsr $220b6(pc) */
    r->pc = 0x000220B6u;
    if (Kk_0220B6(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u || r->pc == 0x00000CFEu) return 0;
L_021D5E:
    if (rd16(m, r->a[2] + 0x62u) != 0x0001u) goto L_021D3C;            /* 0x021D5E..0x021D64 cmpi.w #$1, $62(a2) ; bne.b $21d3c */
    r->d[0] = 0xFFFFFFFFu;                                             /* 0x021D66 moveq #$ff, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x4u));              /* 0x021D68 move.w $4(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0020u)); /* 0x021D6C subi.w #$20, d0 */
    push_long(m, r, r->d[0]);                                          /* 0x021D70 move.l d0, -(a7) */
    push_word(m, r, 0x004Cu);                                          /* 0x021D72 move.w #$4c, -(a7) */
    push_long(m, r, 0x00021D7Au);                                      /* 0x021D76 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x021D7A addq.l #$6, a7 */
    r->d[0] = 0u;                                                      /* 0x021D7C moveq #$0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x4u));              /* 0x021D7E move.w $4(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0020u)); /* 0x021D82 addi.w #$20, d0 */
    push_long(m, r, r->d[0]);                                          /* 0x021D86 move.l d0, -(a7) */
    push_word(m, r, 0x004Cu);                                          /* 0x021D88 move.w #$4c, -(a7) */
    push_long(m, r, 0x00021D90u);                                      /* 0x021D8C jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x021D90 addq.l #$6, a7 */
    goto L_021D3C;                                                     /* 0x021D92 bra.b $21d3c */
L_021D94:
    r->a[4] = 0x00023150u;                                             /* 0x021D94 lea.l $23150(pc), a4 */
    r->d[0] = 0u;                                                      /* 0x021D98 moveq #$0, d0 */
    if (rd16(m, rd32(m, r->a[3] + 0x6Cu) + 0x1Au) == 0x000Fu) goto L_021D32; /* 0x021D9A..0x021DA4 cmpi.w #$f, ([$6c, a3], $1a) ; beq.b $21d32 */
    r->a[4] = 0x00023206u;                                             /* 0x021DA6 lea.l $23206(pc), a4 */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x021DAA clr.w $62(a2) */
    wr16(m, r->a[3] + 0x5Cu, 0u);                                      /* 0x021DAE clr.w $5c(a3) */
L_021DB2:
    if (rd16(m, r->a[2] + 0x62u) == 0x0005u) goto L_021DC0;            /* 0x021DB2..0x021DB8 cmpi.w #$5, $62(a2) ; beq.b $21dc0 */
    push_long(m, r, 0x00021DBEu);                                      /* 0x021DBA jsr $220b6(pc) */
    r->pc = 0x000220B6u;
    if (Kk_0220B6(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u || r->pc == 0x00000CFEu) return 0;
L_021DBE:
    goto L_021DB2;                                                     /* 0x021DBE bra.b $21db2 */
L_021DC0:
    push_long(m, r, 0x00021DC4u);                                      /* 0x021DC0 jsr $2218a(pc) */
    if (Kk_02218A(m, r) < 0) return -1;
    push_long(m, r, 0x00021DC8u);                                      /* 0x021DC4 jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
L_021DC8:
    r->d[7] = set_word(r->d[7], rd16(m, 0x00021600u + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x021DC8 move.w $f836(a16, d0.w * 2), d7 */
    r->a[4] = 0x0002328Eu;                                             /* 0x021DCE lea.l $2328e(pc), a4 */
    wr16(m, r->a[2] + 0x12u, (uint16_t)(rd16(m, r->a[2] + 0x12u) + 0x0008u)); /* 0x021DD2 addq.w #$8, $12(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x021DD6 clr.w $62(a2) */
    wr16(m, r->a[2] + 0x44u, 0u);                                      /* 0x021DDA clr.w $44(a2) */
    wr16(m, r->a[2] + 0x46u, 0x0080u);                                 /* 0x021DDE move.w #$80, $46(a2) */
L_021DE4:
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 0x0001u)); /* 0x021DE4..0x021DE6 subq.w #$1, d7 ; beq.b $21d94 */
    if ((uint16_t)r->d[7] == 0u) goto L_021D94;
L_021DE8:
    push_long(m, r, 0x00021DECu);                                      /* 0x021DE8 jsr $21e72(pc) */
    if (sub_021E72(m, r) < 0) return -1;
    r->a[0] = r->a[4];                                                 /* 0x021DEC movea.l a4, a0 */
    push_long(m, r, 0x00021DF4u);                                      /* 0x021DEE jsr $3c5cc.l */
    if (Kk_03C5CC(m, r) < 0) return -1;
    r->a[0] = r->a[4];                                                 /* 0x021DF4 movea.l a4, a0 */
    push_long(m, r, 0x00021DFCu);                                      /* 0x021DF6 jsr $3c546.l */
    if (Kk_03C546(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x021DFC move.w #$1, -(a7) */
    push_long(m, r, 0x00021E04u);                                      /* 0x021E00 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_021E04:
    r->a[7] += 2u;                                                     /* 0x021E04 addq.l #$2, a7 */
    if (rd16(m, rd32(m, r->a[3] + 0x6Cu) + 0x1Au) == 0x0033u) goto L_021ED4; /* 0x021E06..0x021E10 cmpi.w #$33, ([$6c, a3], $1a) ; beq.w $21ed4 */
    if (rd16(m, r->a[3] + 0x1Au) != 0u) goto L_021D94;                 /* 0x021E14..0x021E18 tst.w $1a(a3) ; bne.w $21d94 */
    if (rd16(m, r->a[3] + 0x58u) == 0x002Bu) goto L_021D94;            /* 0x021E1C..0x021E22 cmpi.w #$2b, $58(a3) ; beq.w $21d94 */
    if ((rd8(m, a5 + 0x13A9u) & 0x1u) != 0u) goto L_021DE8;            /* 0x021E26..0x021E2C btst.b #$0, $13a9(a5) ; bne.b $21de8 */
    wr16(m, r->a[2] + 0x44u, (uint16_t)(rd16(m, r->a[2] + 0x44u) + 0x0010u)); /* 0x021E2E addi.w #$10, $44(a2) */
    wr16(m, r->a[2] + 0x46u, (uint16_t)(rd16(m, r->a[2] + 0x46u) + 0x0010u)); /* 0x021E34 addi.w #$10, $46(a2) */
    if (rd16(m, r->a[2] + 0x62u) != 0x0001u) goto L_021DE4;            /* 0x021E3A..0x021E40 cmpi.w #$1, $62(a2) ; bne.b $21de4 */
    r->d[0] = 0xFFFFFFFFu;                                             /* 0x021E42 moveq #$ff, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x4u));              /* 0x021E44 move.w $4(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0020u)); /* 0x021E48 subi.w #$20, d0 */
    push_long(m, r, r->d[0]);                                          /* 0x021E4C move.l d0, -(a7) */
    push_word(m, r, 0x004Cu);                                          /* 0x021E4E move.w #$4c, -(a7) */
    push_long(m, r, 0x00021E56u);                                      /* 0x021E52 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x021E56 addq.l #$6, a7 */
    r->d[0] = 0u;                                                      /* 0x021E58 moveq #$0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x4u));              /* 0x021E5A move.w $4(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0020u)); /* 0x021E5E addi.w #$20, d0 */
    push_long(m, r, r->d[0]);                                          /* 0x021E62 move.l d0, -(a7) */
    push_word(m, r, 0x004Cu);                                          /* 0x021E64 move.w #$4c, -(a7) */
    push_long(m, r, 0x00021E6Cu);                                      /* 0x021E68 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x021E6C addq.l #$6, a7 */
    goto L_021DE4;                                                     /* 0x021E6E bra.w $21de4 */
L_021EB6:
    r->a[4] = 0x00023482u;                                             /* 0x021EB6 lea.l $23482(pc), a4 */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x021EBA clr.w $62(a2) */
L_021EBE:
    if (rd16(m, r->a[2] + 0x62u) == 0x0007u) goto L_021ECC;            /* 0x021EBE..0x021EC4 cmpi.w #$7, $62(a2) ; beq.b $21ecc */
    push_long(m, r, 0x00021ECAu);                                      /* 0x021EC6 jsr $220b6(pc) */
    r->pc = 0x000220B6u;
    if (Kk_0220B6(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u || r->pc == 0x00000CFEu) return 0;
L_021ECA:
    goto L_021EBE;                                                     /* 0x021ECA bra.b $21ebe */
L_021ECC:
    push_long(m, r, 0x00021ED0u);                                      /* 0x021ECC jsr $2218a(pc) */
    if (Kk_02218A(m, r) < 0) return -1;
    push_long(m, r, 0x00021ED4u);                                      /* 0x021ED0 jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
L_021ED4:
    r->a[4] = 0x000233E0u;                                             /* 0x021ED4 lea.l $233e0(pc), a4 */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x021ED8 clr.w $62(a2) */
L_021EDC:
    if (rd16(m, rd32(m, r->a[3] + 0x6Cu) + 0x1Au) != 0x0033u) goto L_021EB6; /* 0x021EDC..0x021EE6 cmpi.w #$33, ([$6c, a3], $1a) ; bne.b $21eb6 */
    push_long(m, r, 0x00021EECu);                                      /* 0x021EE8 jsr $220b6(pc) */
    r->pc = 0x000220B6u;
    if (Kk_0220B6(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u || r->pc == 0x00000CFEu) return 0;
L_021EEC:
    if (rd16(m, r->a[2] + 0x62u) != 0x0001u) goto L_021EDC;            /* 0x021EEC..0x021EF2 cmpi.w #$1, $62(a2) ; bne.b $21edc */
    r->d[0] = 0xFFFFFFFFu;                                             /* 0x021EF4 moveq #$ff, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x4u));              /* 0x021EF6 move.w $4(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0020u)); /* 0x021EFA subi.w #$20, d0 */
    push_long(m, r, r->d[0]);                                          /* 0x021EFE move.l d0, -(a7) */
    push_word(m, r, 0x004Cu);                                          /* 0x021F00 move.w #$4c, -(a7) */
    push_long(m, r, 0x00021F08u);                                      /* 0x021F04 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x021F08 addq.l #$6, a7 */
    r->d[0] = 0u;                                                      /* 0x021F0A moveq #$0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x4u));              /* 0x021F0C move.w $4(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0020u)); /* 0x021F10 addi.w #$20, d0 */
    push_long(m, r, r->d[0]);                                          /* 0x021F14 move.l d0, -(a7) */
    push_word(m, r, 0x004Cu);                                          /* 0x021F16 move.w #$4c, -(a7) */
    push_long(m, r, 0x00021F1Eu);                                      /* 0x021F1A jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x021F1E addq.l #$6, a7 */
    goto L_021EDC;                                                     /* 0x021F20 bra.b $21edc */
}
