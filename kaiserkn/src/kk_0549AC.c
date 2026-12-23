/* ROM 0x0549AC: end of a round against the last rival, task body: 0x0549AC player 1, 0x0549D0 player 2, 0x054B3E */
#include "kk_auto.h"

/* ROM 0x096D0A: sound command (word in the stack), only when the sound is on: 0x096D1A */
static int sKk_096D0A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 + 0x1398u) < 0) { const uint32_t ret = rd32(m, r->a[7]); if (Kk_096D1A(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x096D0A..0x096D0E tst.b $1398(a5) ; bmi.b $96d1a */
    if ((rd8(m, a5 + 0x3156u) & 0x40u) != 0u) { const uint32_t ret = rd32(m, r->a[7]); if (Kk_096D1A(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x096D10..0x096D16 btst.b #$6, $3156(a5) ; bne.b $96d1a */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x096D18 rts  */
    return 0;
}

/* ROM 0x0024FE: clear the character layer 0x611000 and its line scroll */
static int sKk_0024FE(const f3mem_t *m, f3regs_t *r)
{

    r->a[0] = 0x00611000u;                                             /* 0x0024FE lea.l $611000.l, a0 */
    r->d[1] = 0x00001000u;                                             /* 0x002504 move.l #$1000, d1 */
    push_long(m, r, 0x00002510u);                                      /* 0x00250A jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) return -1;
    r->a[0] = 0x0062A200u;                                             /* 0x002510 lea.l $62a200.l, a0 */
    r->d[1] = 0x00000200u;                                             /* 0x002516 move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                              /* 0x00251C move.w #$3f, d0 */
    { const uint32_t ret = rd32(m, r->a[7]); if (Kk_001FC6(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x002520 jmp $1fc6.l */
}


int Kk_0549AC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x000549ACu: goto L_0549AC;
    case 0x000549BCu: goto L_0549BC;
    case 0x000549D0u: goto L_0549D0;
    case 0x000549E0u: goto L_0549E0;
    case 0x000549FAu: goto L_0549FA;
    case 0x00054A1Au: goto L_054A1A;
    case 0x00054A60u: goto L_054A60;
    case 0x00054A86u: goto L_054A86;
    case 0x00054AC4u: goto L_054AC4;
    case 0x00054ADEu: goto L_054ADE;
    case 0x00054AF4u: goto L_054AF4;
    case 0x00054AFEu: goto L_054AFE;
    case 0x00054B20u: goto L_054B20;
    case 0x00054B3Eu: goto L_054B3E;
    case 0x00054B4Eu: goto L_054B4E;
    case 0x00054B6Eu: goto L_054B6E;
    case 0x00054BAEu: goto L_054BAE;
    case 0x00054BCCu: goto L_054BCC;
    case 0x00054C0Au: goto L_054C0A;
    case 0x00054C28u: goto L_054C28;
    case 0x00054C34u: goto L_054C34;
    case 0x00054C3Eu: goto L_054C3E;
    case 0x00054C60u: goto L_054C60;
    default: return -1;
    }

L_0549AC:
    r->a[1] = a5 + 0x33CCu;                                            /* 0x0549AC lea.l $33cc(a5), a1 */
    push_long(m, r, 0x000549B4u);                                      /* 0x0549B0 jsr $56a52(pc) */
    if (Kk_056A52(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x0549B4 move.w #$1, -(a7) */
    push_long(m, r, 0x000549BCu);                                      /* 0x0549B8 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0549BC:
    r->a[7] += 2u;                                                     /* 0x0549BC addq.l #$2, a7 */
    r->a[0] = a5 + 0x6335u;                                            /* 0x0549BE lea.l $6335(a5), a0 */
    wr16(m, r->a[0], 0u);                                              /* 0x0549C2 clr.w (a0) */
    wr8(m, r->a[0] + 0x2u, 0u);                                        /* 0x0549C4 clr.b $2(a0) */
    wr16(m, r->a[0] + 0x3u, 0u);                                       /* 0x0549C8 clr.w $3(a0) */
    goto L_0549F6;                                                     /* 0x0549CC bra.w $549f6 */
L_0549D0:
    r->a[1] = a5 + 0x31CCu;                                            /* 0x0549D0 lea.l $31cc(a5), a1 */
    push_long(m, r, 0x000549D8u);                                      /* 0x0549D4 jsr $56a52(pc) */
    if (Kk_056A52(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x0549D8 move.w #$1, -(a7) */
    push_long(m, r, 0x000549E0u);                                      /* 0x0549DC jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0549E0:
    r->a[7] += 2u;                                                     /* 0x0549E0 addq.l #$2, a7 */
    r->a[0] = a5 + 0x6335u;                                            /* 0x0549E2 lea.l $6335(a5), a0 */
    wr16(m, r->a[0], 0x0001u);                                         /* 0x0549E6 move.w #$1, (a0) */
    wr8(m, r->a[0] + 0x2u, 0u);                                        /* 0x0549EA clr.b $2(a0) */
    wr16(m, r->a[0] + 0x3u, 0u);                                       /* 0x0549EE clr.w $3(a0) */
    goto L_0549F6;                                                     /* 0x0549F2 bra.w $549f6 */
L_0549F6:
    push_long(m, r, 0x000549FAu);                                      /* 0x0549F6 jsr $55b82(pc) */
    r->pc = 0x00055B82u;
    return 0;
L_0549FA:
    push_long(m, r, 0x00056ADEu);                                      /* 0x0549FA move.l #$56ade, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x054A00 move.w #$3, -(a7) */
    push_long(m, r, 0x00054A08u);                                      /* 0x054A04 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x054A08 addq.l #$6, a7 */
L_054A0A:
    push_long(m, r, 0x00054A0Eu);                                      /* 0x054A0A jsr $54db0(pc) */
    if (Kk_054DB0(m, r) < 0) return -1;
    push_long(m, r, 0x00054A12u);                                      /* 0x054A0E jsr $54e02(pc) */
    if (Kk_054E02(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x054A12 move.w #$1, -(a7) */
    push_long(m, r, 0x00054A1Au);                                      /* 0x054A16 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_054A1A:
    r->a[7] += 2u;                                                     /* 0x054A1A addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x631Au) & 0x8u) == 0u) goto L_054A0A;            /* 0x054A1C..0x054A22 btst.b #$3, $631a(a5) ; beq.b $54a0a */
    wr8(m, a5 + 0x6317u, (uint8_t)(rd8(m, a5 + 0x6317u) | 0x1u));      /* 0x054A24 bset.b #$0, $6317(a5) */
    if (rd8(m, a5 - 0x7EF4u) == 0u) { r->pc = 0x00054508u; return 0; } /* 0x054A2A..0x054A2E tst.b -$7ef4(a5) ; beq.w $54508 */
    wr8(m, a5 + 0x6316u, (uint8_t)(rd8(m, a5 + 0x6316u) & ~0x4u));     /* 0x054A32 bclr.b #$2, $6316(a5) */
    wr8(m, a5 + 0x6316u, (uint8_t)(rd8(m, a5 + 0x6316u) | 0x40u));     /* 0x054A38 bset.b #$6, $6316(a5) */
    wr8(m, a5 + 0x13CFu, 0xFFu);                                       /* 0x054A3E st.b $13cf(a5) */
    push_word(m, r, 0x003Cu);                                          /* 0x054A42 move.w #$3c, -(a7) */
    push_long(m, r, 0x00054A4Au);                                      /* 0x054A46 jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x054A4A addq.l #$2, a7 */
    r->d[2] = set_word(r->d[2], 0u);                                   /* 0x054A4C clr.w d2 */
    r->d[3] = set_word(r->d[3], 0u);                                   /* 0x054A4E clr.w d3 */
L_054A50:
    push_long(m, r, 0x00054A54u);                                      /* 0x054A50 jsr $54db0(pc) */
    if (Kk_054DB0(m, r) < 0) return -1;
    push_long(m, r, 0x00054A58u);                                      /* 0x054A54 jsr $54e02(pc) */
    if (Kk_054E02(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x054A58 move.w #$1, -(a7) */
    push_long(m, r, 0x00054A60u);                                      /* 0x054A5C jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_054A60:
    r->a[7] += 2u;                                                     /* 0x054A60 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6316u) & 0x20u) != 0u) goto L_054A70;           /* 0x054A62..0x054A68 btst.b #$5, $6316(a5) ; bne.w $54a70 */
    goto L_054A50;                                                     /* 0x054A6C bra.w $54a50 */
L_054A70:
    wr8(m, a5 + 0x631Au, (uint8_t)(rd8(m, a5 + 0x631Au) | 0x4u));      /* 0x054A70 bset.b #$2, $631a(a5) */
    push_long(m, r, 0x00054A7Au);                                      /* 0x054A76 jsr $54db0(pc) */
    if (Kk_054DB0(m, r) < 0) return -1;
    push_long(m, r, 0x00054A7Eu);                                      /* 0x054A7A jsr $54e02(pc) */
    if (Kk_054E02(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x054A7E move.w #$1, -(a7) */
    push_long(m, r, 0x00054A86u);                                      /* 0x054A82 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_054A86:
    r->a[7] += 2u;                                                     /* 0x054A86 addq.l #$2, a7 */
    push_long(m, r, 0x0004F57Cu);                                      /* 0x054A88 move.l #$4f57c, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x054A8E move.w #$3, -(a7) */
    push_long(m, r, 0x00054A96u);                                      /* 0x054A92 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x054A96 addq.l #$6, a7 */
    push_long(m, r, 0x00065E54u);                                      /* 0x054A98 move.l #$65e54, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x054A9E move.w #$3, -(a7) */
    push_long(m, r, 0x00054AA6u);                                      /* 0x054AA2 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x054AA6 addq.l #$6, a7 */
    push_word(m, r, 0x01ECu);                                          /* 0x054AA8 move.w #$1ec, -(a7) */
    push_long(m, r, 0x00054AB2u);                                      /* 0x054AAC jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x054AB2 addq.l #$2, a7 */
L_054AB4:
    push_long(m, r, 0x00054AB8u);                                      /* 0x054AB4 jsr $54db0(pc) */
    if (Kk_054DB0(m, r) < 0) return -1;
    push_long(m, r, 0x00054ABCu);                                      /* 0x054AB8 jsr $54e02(pc) */
    if (Kk_054E02(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x054ABC move.w #$1, -(a7) */
    push_long(m, r, 0x00054AC4u);                                      /* 0x054AC0 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_054AC4:
    r->a[7] += 2u;                                                     /* 0x054AC4 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6317u) & 0x2u) == 0u) goto L_054AB4;            /* 0x054AC6..0x054ACC btst.b #$1, $6317(a5) ; beq.w $54ab4 */
    wr8(m, a5 + 0x6316u, (uint8_t)(rd8(m, a5 + 0x6316u) | 0x10u));     /* 0x054AD0 bset.b #$4, $6316(a5) */
    push_word(m, r, 0x0001u);                                          /* 0x054AD6 move.w #$1, -(a7) */
    push_long(m, r, 0x00054ADEu);                                      /* 0x054ADA jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_054ADE:
    r->a[7] += 2u;                                                     /* 0x054ADE addq.l #$2, a7 */
    push_long(m, r, 0x00054AE6u);                                      /* 0x054AE0 jsr $24fe.l */
    if (sKk_0024FE(m, r) < 0) return -1;
    r->a[2] = a5 + 0x31CCu;                                            /* 0x054AE6 lea.l $31cc(a5), a2 */
    r->d[0] = set_word(r->d[0], 0x006Au);                              /* 0x054AEA move.w #$6a, d0 */
    push_long(m, r, 0x00054AF4u);                                      /* 0x054AEE jsr $5edce.l */
    r->pc = 0x0005EDCEu;
    return 0;
L_054AF4:
    r->d[0] = set_word(r->d[0], 0x0066u);                              /* 0x054AF4 move.w #$66, d0 */
    push_long(m, r, 0x00054AFEu);                                      /* 0x054AF8 jsr $5edce.l */
    r->pc = 0x0005EDCEu;
    return 0;
L_054AFE:
    push_long(m, r, 0x000560F8u);                                      /* 0x054AFE move.l #$560f8, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x054B04 move.w #$3, -(a7) */
    push_long(m, r, 0x00054B0Cu);                                      /* 0x054B08 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x054B0C addq.l #$6, a7 */
    push_word(m, r, 0x003Du);                                          /* 0x054B0E move.w #$3d, -(a7) */
    push_long(m, r, 0x00054B16u);                                      /* 0x054B12 jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x054B16 addq.l #$2, a7 */
    push_word(m, r, 0x0010u);                                          /* 0x054B18 move.w #$10, -(a7) */
    push_long(m, r, 0x00054B20u);                                      /* 0x054B1C jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_054B20:
    r->a[7] += 2u;                                                     /* 0x054B20 addq.l #$2, a7 */
    r->a[0] = a5 + 0x6335u;                                            /* 0x054B22 lea.l $6335(a5), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x054B26..0x054B28 move.w (a0), d0 ; beq.b $54b2e */
    if ((uint16_t)r->d[0] == 0u) goto L_054B2E;
    r->d[0] = set_word(r->d[0], 0xFFFFu);                              /* 0x054B2A move.w #$ffff, d0 */
L_054B2E:
    push_long(m, r, r->d[0]);                                          /* 0x054B2E move.l d0, -(a7) */
    push_word(m, r, 0x003Du);                                          /* 0x054B30 move.w #$3d, -(a7) */
    push_long(m, r, 0x00054B38u);                                      /* 0x054B34 jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x054B38 addq.l #$6, a7 */
    { r->pc = 0x00054620u; return 0; }                                 /* 0x054B3A bra.w $54620 */
L_054B3E:
    r->a[0] = a5 + 0x6335u;                                            /* 0x054B3E lea.l $6335(a5), a0 */
    wr8(m, r->a[0] + 0x2u, 0u);                                        /* 0x054B42 clr.b $2(a0) */
    wr16(m, r->a[0] + 0x3u, 0u);                                       /* 0x054B46 clr.w $3(a0) */
    push_long(m, r, 0x00054B4Eu);                                      /* 0x054B4A jsr $55b82(pc) */
    r->pc = 0x00055B82u;
    return 0;
L_054B4E:
    push_long(m, r, 0x00056ADEu);                                      /* 0x054B4E move.l #$56ade, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x054B54 move.w #$3, -(a7) */
    push_long(m, r, 0x00054B5Cu);                                      /* 0x054B58 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x054B5C addq.l #$6, a7 */
L_054B5E:
    push_long(m, r, 0x00054B62u);                                      /* 0x054B5E jsr $54db0(pc) */
    if (Kk_054DB0(m, r) < 0) return -1;
    push_long(m, r, 0x00054B66u);                                      /* 0x054B62 jsr $54e02(pc) */
    if (Kk_054E02(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x054B66 move.w #$1, -(a7) */
    push_long(m, r, 0x00054B6Eu);                                      /* 0x054B6A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_054B6E:
    r->a[7] += 2u;                                                     /* 0x054B6E addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x631Au) & 0x8u) == 0u) goto L_054B5E;            /* 0x054B70..0x054B76 btst.b #$3, $631a(a5) ; beq.b $54b5e */
    if (rd8(m, a5 - 0x7EF4u) == 0u) { r->pc = 0x00054508u; return 0; } /* 0x054B78..0x054B7C tst.b -$7ef4(a5) ; beq.w $54508 */
    wr8(m, a5 + 0x6316u, (uint8_t)(rd8(m, a5 + 0x6316u) & ~0x4u));     /* 0x054B80 bclr.b #$2, $6316(a5) */
    wr8(m, a5 + 0x6316u, (uint8_t)(rd8(m, a5 + 0x6316u) | 0x40u));     /* 0x054B86 bset.b #$6, $6316(a5) */
    wr8(m, a5 + 0x13CFu, 0xFFu);                                       /* 0x054B8C st.b $13cf(a5) */
    push_word(m, r, 0x003Cu);                                          /* 0x054B90 move.w #$3c, -(a7) */
    push_long(m, r, 0x00054B98u);                                      /* 0x054B94 jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x054B98 addq.l #$2, a7 */
    r->d[2] = set_word(r->d[2], 0u);                                   /* 0x054B9A clr.w d2 */
    r->d[3] = set_word(r->d[3], 0u);                                   /* 0x054B9C clr.w d3 */
L_054B9E:
    push_long(m, r, 0x00054BA2u);                                      /* 0x054B9E jsr $54db0(pc) */
    if (Kk_054DB0(m, r) < 0) return -1;
    push_long(m, r, 0x00054BA6u);                                      /* 0x054BA2 jsr $54e02(pc) */
    if (Kk_054E02(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x054BA6 move.w #$1, -(a7) */
    push_long(m, r, 0x00054BAEu);                                      /* 0x054BAA jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_054BAE:
    r->a[7] += 2u;                                                     /* 0x054BAE addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6316u) & 0x20u) != 0u) goto L_054BBE;           /* 0x054BB0..0x054BB6 btst.b #$5, $6316(a5) ; bne.w $54bbe */
    goto L_054B9E;                                                     /* 0x054BBA bra.w $54b9e */
L_054BBE:
    wr8(m, a5 + 0x631Au, (uint8_t)(rd8(m, a5 + 0x631Au) | 0x4u));      /* 0x054BBE bset.b #$2, $631a(a5) */
    push_word(m, r, 0x0001u);                                          /* 0x054BC4 move.w #$1, -(a7) */
    push_long(m, r, 0x00054BCCu);                                      /* 0x054BC8 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_054BCC:
    r->a[7] += 2u;                                                     /* 0x054BCC addq.l #$2, a7 */
    push_long(m, r, 0x0004F57Cu);                                      /* 0x054BCE move.l #$4f57c, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x054BD4 move.w #$3, -(a7) */
    push_long(m, r, 0x00054BDCu);                                      /* 0x054BD8 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x054BDC addq.l #$6, a7 */
    push_long(m, r, 0x00065E54u);                                      /* 0x054BDE move.l #$65e54, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x054BE4 move.w #$3, -(a7) */
    push_long(m, r, 0x00054BECu);                                      /* 0x054BE8 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x054BEC addq.l #$6, a7 */
    push_word(m, r, 0x01ECu);                                          /* 0x054BEE move.w #$1ec, -(a7) */
    push_long(m, r, 0x00054BF8u);                                      /* 0x054BF2 jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x054BF8 addq.l #$2, a7 */
L_054BFA:
    push_long(m, r, 0x00054BFEu);                                      /* 0x054BFA jsr $54db0(pc) */
    if (Kk_054DB0(m, r) < 0) return -1;
    push_long(m, r, 0x00054C02u);                                      /* 0x054BFE jsr $54e02(pc) */
    if (Kk_054E02(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x054C02 move.w #$1, -(a7) */
    push_long(m, r, 0x00054C0Au);                                      /* 0x054C06 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_054C0A:
    r->a[7] += 2u;                                                     /* 0x054C0A addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6317u) & 0x2u) != 0u) goto L_054C1A;            /* 0x054C0C..0x054C12 btst.b #$1, $6317(a5) ; bne.w $54c1a */
    goto L_054BFA;                                                     /* 0x054C16 bra.w $54bfa */
L_054C1A:
    wr8(m, a5 + 0x6316u, (uint8_t)(rd8(m, a5 + 0x6316u) | 0x10u));     /* 0x054C1A bset.b #$4, $6316(a5) */
    push_word(m, r, 0x0001u);                                          /* 0x054C20 move.w #$1, -(a7) */
    push_long(m, r, 0x00054C28u);                                      /* 0x054C24 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_054C28:
    r->a[7] += 2u;                                                     /* 0x054C28 addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], 0x006Au);                              /* 0x054C2A move.w #$6a, d0 */
    push_long(m, r, 0x00054C34u);                                      /* 0x054C2E jsr $5edce.l */
    r->pc = 0x0005EDCEu;
    return 0;
L_054C34:
    r->d[0] = set_word(r->d[0], 0x0066u);                              /* 0x054C34 move.w #$66, d0 */
    push_long(m, r, 0x00054C3Eu);                                      /* 0x054C38 jsr $5edce.l */
    r->pc = 0x0005EDCEu;
    return 0;
L_054C3E:
    push_long(m, r, 0x000560F8u);                                      /* 0x054C3E move.l #$560f8, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x054C44 move.w #$3, -(a7) */
    push_long(m, r, 0x00054C4Cu);                                      /* 0x054C48 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x054C4C addq.l #$6, a7 */
    push_word(m, r, 0x003Du);                                          /* 0x054C4E move.w #$3d, -(a7) */
    push_long(m, r, 0x00054C56u);                                      /* 0x054C52 jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x054C56 addq.l #$2, a7 */
    push_word(m, r, 0x0010u);                                          /* 0x054C58 move.w #$10, -(a7) */
    push_long(m, r, 0x00054C60u);                                      /* 0x054C5C jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_054C60:
    r->a[7] += 2u;                                                     /* 0x054C60 addq.l #$2, a7 */
    r->a[0] = a5 + 0x6335u;                                            /* 0x054C62 lea.l $6335(a5), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x054C66..0x054C68 move.w (a0), d0 ; bne.b $54c78 */
    if ((uint16_t)r->d[0] != 0u) goto L_054C78;
    r->d[0] = set_word(r->d[0], 0xFFFFu);                              /* 0x054C6A move.w #$ffff, d0 */
    r->a[1] = a5 + 0x31CCu;                                            /* 0x054C6E lea.l $31cc(a5), a1 */
    push_long(m, r, 0x00054C76u);                                      /* 0x054C72 jsr $56a52(pc) */
    if (Kk_056A52(m, r) < 0) return -1;
    goto L_054C84;                                                     /* 0x054C76 bra.b $54c84 */
L_054C78:
    r->a[1] = a5 + 0x33CCu;                                            /* 0x054C78 lea.l $33cc(a5), a1 */
    push_long(m, r, 0x00054C80u);                                      /* 0x054C7C jsr $56a52(pc) */
    if (Kk_056A52(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x0000u);                              /* 0x054C80 move.w #$0, d0 */
L_054C84:
    push_long(m, r, r->d[0]);                                          /* 0x054C84 move.l d0, -(a7) */
    push_word(m, r, 0x003Du);                                          /* 0x054C86 move.w #$3d, -(a7) */
    push_long(m, r, 0x00054C8Eu);                                      /* 0x054C8A jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x054C8E addq.l #$6, a7 */
    { r->pc = 0x00054620u; return 0; }                                 /* 0x054C90 bra.w $54620 */
}
