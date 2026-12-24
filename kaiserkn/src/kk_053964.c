/* ROM 0x053964: end of a match, task body (goes on from 0x05367A..0x0540B0): 0x053964 / 0x053AD2 next match of the story, 0x053B74 / 0x053B96 / 0x053BE2 wait for the start button of the players, 0x053C94 continue screen, 0x053DC8..0x053F30 a new player, 0x053FCC game over, 0x054038 end of the stage */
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

/* ROM 0x056C30: D0 = result code of the match (A5+0x631B) from the table 0x056C3E */
static int sKk_056C30(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    r->d[0] = 0u;                                                      /* 0x056C30 moveq #$0, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 + 0x631Bu);          /* 0x056C32 move.b $631b(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x056C36 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x00056C3Eu + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x056C38 move.w $56c3e(pc, d0.w), d0 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x056C3C rts  */
    return 0;
}

int Kk_053964(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x05398Au: goto L_05398A;
    case 0x00053964u: goto L_053964;
    case 0x00053968u: goto L_053968;
    case 0x00053990u: goto L_053990;
    case 0x000539B2u: goto L_0539B2;
    case 0x000539EAu: goto L_0539EA;
    case 0x00053A04u: goto L_053A04;
    case 0x00053A2Eu: goto L_053A2E;
    case 0x00053A3Au: goto L_053A3A;
    case 0x00053A5Au: goto L_053A5A;
    case 0x00053A60u: goto L_053A60;
    case 0x00053A78u: goto L_053A78;
    case 0x00053AA8u: goto L_053AA8;
    case 0x00053ABCu: goto L_053ABC;
    case 0x00053AC4u: goto L_053AC4;
    case 0x00053AD2u: goto L_053AD2;
    case 0x00053B02u: goto L_053B02;
    case 0x00053B1Eu: goto L_053B1E;
    case 0x00053B38u: goto L_053B38;
    case 0x00053B4Au: goto L_053B4A;
    case 0x00053B5Au: goto L_053B5A;
    case 0x00053B60u: goto L_053B60;
    case 0x00053B74u: goto L_053B74;
    case 0x00053B96u: goto L_053B96;
    case 0x00053BC4u: goto L_053BC4;
    case 0x00053BD2u: goto L_053BD2;
    case 0x00053BDAu: goto L_053BDA;
    case 0x00053BE2u: goto L_053BE2;
    case 0x00053BFAu: goto L_053BFA;
    case 0x00053C08u: goto L_053C08;
    case 0x00053C10u: goto L_053C10;
    case 0x00053C2Eu: goto L_053C2E;
    case 0x00053C9Cu: goto L_053C9C;
    case 0x00053D2Eu: goto L_053D2E;
    case 0x00053D94u: goto L_053D94;
    case 0x00053DAEu: goto L_053DAE;
    case 0x00053DC8u: goto L_053DC8;
    case 0x00053DD4u: goto L_053DD4;
    case 0x00053E0Au: goto L_053E0A;
    case 0x00053E4Eu: goto L_053E4E;
    case 0x00053E62u: goto L_053E62;
    case 0x00053E88u: goto L_053E88;
    case 0x00053E94u: goto L_053E94;
    case 0x00053EBCu: goto L_053EBC;
    case 0x00053EE0u: goto L_053EE0;
    case 0x00053EF6u: goto L_053EF6;
    case 0x00053F02u: goto L_053F02;
    case 0x00053F06u: goto L_053F06;
    case 0x00053F12u: goto L_053F12;
    case 0x00053F30u: goto L_053F30;
    case 0x00053F48u: goto L_053F48;
    case 0x00053FC6u: goto L_053FC6;
    case 0x00053FCCu: goto L_053FCC;
    case 0x00053FF6u: goto L_053FF6;
    case 0x0005400Eu: goto L_05400E;
    case 0x00054032u: goto L_054032;
    case 0x0005405Eu: goto L_05405E;
    case 0x0005407Cu: goto L_05407C;
    case 0x0005408Cu: goto L_05408C;
    case 0x000540A6u: goto L_0540A6;
    default: return -1;
    }

L_053964:
    push_long(m, r, 0x00053968u);                                      /* 0x053964 jsr $5581c(pc) */
    r->pc = 0x0005581Cu;
    return 0;
L_053968:
    push_word(m, r, 0x0003u);                                          /* 0x053968 move.w #$3, -(a7) */
    push_long(m, r, 0x00053970u);                                      /* 0x05396C jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x053970 addq.l #$2, a7 */
    push_word(m, r, 0x002Bu);                                          /* 0x053972 move.w #$2b, -(a7) */
    push_long(m, r, 0x0005397Au);                                      /* 0x053976 jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x05397A addq.l #$2, a7 */
    push_word(m, r, 0x003Du);                                          /* 0x05397C move.w #$3d, -(a7) */
    push_long(m, r, 0x00053984u);                                      /* 0x053980 jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x053984 addq.l #$2, a7 */
    push_word(m, r, rd16(m, a5 + 0x6364u));                            /* 0x053986 move.w $6364(a5), -(a7) */
L_05398A:
    push_long(m, r, 0x00053990u);                                      /* 0x05398A jsr $96ed4.l */
    r->pc = 0x00096ED4u;
    return 0;
L_053990:
    r->a[7] += 2u;                                                     /* 0x053990 addq.l #$2, a7 */
    if ((int8_t)rd8(m, a5 + 0x13CDu) < 0) goto L_0539B6;               /* 0x053992..0x053996 tst.b $13cd(a5) ; bmi.w $539b6 */
    wr16(m, a5 + 0x6364u, 0x0210u);                                    /* 0x05399A move.w #$210, $6364(a5) */
    push_word(m, r, rd16(m, a5 + 0x6364u));                            /* 0x0539A0 move.w $6364(a5), -(a7) */
    push_long(m, r, 0x000539AAu);                                      /* 0x0539A4 jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x0539AA addq.l #$2, a7 */
    push_long(m, r, 0x000539B2u);                                      /* 0x0539AC jsr $6c556.l */
    r->pc = 0x0006C556u;
    return 0;
L_0539B2:
    { r->pc = 0x00053588u; return 0; }                                 /* 0x0539B2 bra.w $53588 */
L_0539B6:
    wr8(m, a5 + 0x13CFu, 0u);                                          /* 0x0539B6 sf.b $13cf(a5) */
    push_word(m, r, 0x0011u);                                          /* 0x0539BA move.w #$11, -(a7) */
    push_long(m, r, 0x000539C2u);                                      /* 0x0539BE jsr $b98.w */
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x0539C2 addq.l #$2, a7 */
    push_word(m, r, 0x0012u);                                          /* 0x0539C4 move.w #$12, -(a7) */
    push_long(m, r, 0x000539CCu);                                      /* 0x0539C8 jsr $b98.w */
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x0539CC addq.l #$2, a7 */
    wr8(m, a5 + 0x139Eu, 0u);                                          /* 0x0539CE clr.b $139e(a5) */
    wr8(m, a5 + 0x13A0u, 0u);                                          /* 0x0539D2 clr.b $13a0(a5) */
    wr8(m, a5 + 0x13C9u, 0xFFu);                                       /* 0x0539D6 move.b #$ff, $13c9(a5) */
    wr8(m, a5 + 0x13CAu, 0xFFu);                                       /* 0x0539DC move.b #$ff, $13ca(a5) */
    push_word(m, r, 0x0001u);                                          /* 0x0539E2 move.w #$1, -(a7) */
    push_long(m, r, 0x000539EAu);                                      /* 0x0539E6 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0539EA:
    r->a[7] += 2u;                                                     /* 0x0539EA addq.l #$2, a7 */
    wr16(m, a5 + 0x6364u, 0x0210u);                                    /* 0x0539EC move.w #$210, $6364(a5) */
    push_word(m, r, rd16(m, a5 + 0x6364u));                            /* 0x0539F2 move.w $6364(a5), -(a7) */
    push_long(m, r, 0x000539FCu);                                      /* 0x0539F6 jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x0539FC addq.l #$2, a7 */
    push_long(m, r, 0x00053A04u);                                      /* 0x0539FE jsr $6c556.l */
    r->pc = 0x0006C556u;
    return 0;
L_053A04:
    push_word(m, r, 0x0000u);                                          /* 0x053A04 move.w #$0, -(a7) */
    push_word(m, r, 0x0050u);                                          /* 0x053A08 move.w #$50, -(a7) */
    push_word(m, r, 0x0040u);                                          /* 0x053A0C move.w #$40, -(a7) */
    push_word(m, r, rd16(m, a5 + 0x6364u));                            /* 0x053A10 move.w $6364(a5), -(a7) */
    push_long(m, r, 0x00053A1Au);                                      /* 0x053A14 jsr $97068.l */
    if (Kk_097068(m, r) < 0) return -1;
    r->a[7] += 8u;                                                     /* 0x053A1A addq.l #$8, a7 */
    push_word(m, r, 0x002Bu);                                          /* 0x053A1C move.w #$2b, -(a7) */
    push_long(m, r, 0x00053A24u);                                      /* 0x053A20 jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x053A24 addq.l #$2, a7 */
    push_word(m, r, 0x0020u);                                          /* 0x053A26 move.w #$20, -(a7) */
    push_long(m, r, 0x00053A2Eu);                                      /* 0x053A2A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_053A2E:
    r->a[7] += 2u;                                                     /* 0x053A2E addq.l #$2, a7 */
    push_word(m, r, rd16(m, a5 + 0x6364u));                            /* 0x053A30 move.w $6364(a5), -(a7) */
    push_long(m, r, 0x00053A3Au);                                      /* 0x053A34 jsr $96ed4.l */
    r->pc = 0x00096ED4u;
    return 0;
L_053A3A:
    r->a[7] += 2u;                                                     /* 0x053A3A addq.l #$2, a7 */
    if (rd8(m, a5 + 0x13CEu) != 0u) goto L_053A72;                     /* 0x053A3C..0x053A40 tst.b $13ce(a5) ; bne.b $53a72 */
    wr16(m, a5 + 0x6364u, 0x0211u);                                    /* 0x053A42 move.w #$211, $6364(a5) */
    push_word(m, r, rd16(m, a5 + 0x6364u));                            /* 0x053A48 move.w $6364(a5), -(a7) */
    push_long(m, r, 0x00053A52u);                                      /* 0x053A4C jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x053A52 addq.l #$2, a7 */
    push_long(m, r, 0x00053A5Au);                                      /* 0x053A54 jsr $86d00.l */
    r->pc = 0x00086D00u;
    return 0;
L_053A5A:
    push_long(m, r, 0x00053A60u);                                      /* 0x053A5A jsr $6f3f0.l */
    r->pc = 0x0006F3F0u;
    return 0;
L_053A60:
    push_long(m, r, 0x0006F582u);                                      /* 0x053A60 move.l #$6f582, -(a7) */
    push_word(m, r, 0x002Bu);                                          /* 0x053A66 move.w #$2b, -(a7) */
    push_long(m, r, 0x00053A6Eu);                                      /* 0x053A6A jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x053A6E addq.l #$6, a7 */
    goto L_053A88;                                                     /* 0x053A70 bra.b $53a88 */
L_053A72:
    push_long(m, r, 0x00053A78u);                                      /* 0x053A72 jsr $6f45c.l */
    r->pc = 0x0006F45Cu;
    return 0;
L_053A78:
    push_long(m, r, 0x0006F558u);                                      /* 0x053A78 move.l #$6f558, -(a7) */
    push_word(m, r, 0x002Bu);                                          /* 0x053A7E move.w #$2b, -(a7) */
    push_long(m, r, 0x00053A86u);                                      /* 0x053A82 jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x053A86 addq.l #$6, a7 */
L_053A88:
    push_word(m, r, 0x0000u);                                          /* 0x053A88 move.w #$0, -(a7) */
    push_word(m, r, 0x0068u);                                          /* 0x053A8C move.w #$68, -(a7) */
    push_word(m, r, 0x0040u);                                          /* 0x053A90 move.w #$40, -(a7) */
    push_word(m, r, rd16(m, a5 + 0x6364u));                            /* 0x053A94 move.w $6364(a5), -(a7) */
    push_long(m, r, 0x00053A9Eu);                                      /* 0x053A98 jsr $97068.l */
    if (Kk_097068(m, r) < 0) return -1;
    r->a[7] += 8u;                                                     /* 0x053A9E addq.l #$8, a7 */
    push_word(m, r, 0x0001u);                                          /* 0x053AA0 move.w #$1, -(a7) */
    push_long(m, r, 0x00053AA8u);                                      /* 0x053AA4 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_053AA8:
    r->a[7] += 2u;                                                     /* 0x053AA8 addq.l #$2, a7 */
    push_long(m, r, 0x00053AAEu);                                      /* 0x053AAA jsr $56c30(pc) */
    if (sKk_056C30(m, r) < 0) return -1;
    wr32(m, a5 - 0x7EE4u, 0u);                                         /* 0x053AAE clr.l -$7ee4(a5) */
    wr32(m, a5 - 0x7EECu, 0u);                                         /* 0x053AB2 clr.l -$7eec(a5) */
    push_long(m, r, 0x00053ABCu);                                      /* 0x053AB6 jsr $6e56a.l */
    r->pc = 0x0006E56Au;
    return 0;
L_053ABC:
    push_word(m, r, 0x0001u);                                          /* 0x053ABC move.w #$1, -(a7) */
    push_long(m, r, 0x00053AC4u);                                      /* 0x053AC0 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_053AC4:
    r->a[7] += 2u;                                                     /* 0x053AC4 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_053ABC;           /* 0x053AC6..0x053ACC btst.b #$5, $67c2(a5) ; bne.b $53abc */
    goto L_054038;                                                     /* 0x053ACE bra.w $54038 */
L_053AD2:
    wr8(m, a5 + 0x139Eu, 0u);                                          /* 0x053AD2 clr.b $139e(a5) */
    wr8(m, a5 + 0x13A0u, 0u);                                          /* 0x053AD6 clr.b $13a0(a5) */
    wr8(m, a5 + 0x13C9u, 0xFFu);                                       /* 0x053ADA move.b #$ff, $13c9(a5) */
    wr8(m, a5 + 0x13CAu, 0xFFu);                                       /* 0x053AE0 move.b #$ff, $13ca(a5) */
    wr8(m, a5 + 0x13CFu, 0u);                                          /* 0x053AE6 sf.b $13cf(a5) */
    push_word(m, r, 0x0011u);                                          /* 0x053AEA move.w #$11, -(a7) */
    push_long(m, r, 0x00053AF2u);                                      /* 0x053AEE jsr $b98.w */
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x053AF2 addq.l #$2, a7 */
    push_word(m, r, 0x0012u);                                          /* 0x053AF4 move.w #$12, -(a7) */
    push_long(m, r, 0x00053AFCu);                                      /* 0x053AF8 jsr $b98.w */
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x053AFC addq.l #$2, a7 */
    push_long(m, r, 0x00053B02u);                                      /* 0x053AFE jsr $5581c(pc) */
    r->pc = 0x0005581Cu;
    return 0;
L_053B02:
    push_word(m, r, 0x0003u);                                          /* 0x053B02 move.w #$3, -(a7) */
    push_long(m, r, 0x00053B0Au);                                      /* 0x053B06 jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x053B0A addq.l #$2, a7 */
    push_word(m, r, 0x003Du);                                          /* 0x053B0C move.w #$3d, -(a7) */
    push_long(m, r, 0x00053B14u);                                      /* 0x053B10 jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x053B14 addq.l #$2, a7 */
    push_word(m, r, 0x0001u);                                          /* 0x053B16 move.w #$1, -(a7) */
    push_long(m, r, 0x00053B1Eu);                                      /* 0x053B1A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_053B1E:
    r->a[7] += 2u;                                                     /* 0x053B1E addq.l #$2, a7 */
    wr16(m, a5 + 0x6364u, 0x0211u);                                    /* 0x053B20 move.w #$211, $6364(a5) */
    push_word(m, r, rd16(m, a5 + 0x6364u));                            /* 0x053B26 move.w $6364(a5), -(a7) */
    push_long(m, r, 0x00053B30u);                                      /* 0x053B2A jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x053B30 addq.l #$2, a7 */
    push_long(m, r, 0x00053B38u);                                      /* 0x053B32 jsr $6c556.l */
    r->pc = 0x0006C556u;
    return 0;
L_053B38:
    push_word(m, r, 0x002Bu);                                          /* 0x053B38 move.w #$2b, -(a7) */
    push_long(m, r, 0x00053B40u);                                      /* 0x053B3C jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x053B40 addq.l #$2, a7 */
    push_word(m, r, 0x0001u);                                          /* 0x053B42 move.w #$1, -(a7) */
    push_long(m, r, 0x00053B4Au);                                      /* 0x053B46 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_053B4A:
    r->a[7] += 2u;                                                     /* 0x053B4A addq.l #$2, a7 */
    if (rd8(m, a5 + 0x13CEu) != 0u) goto L_053A72;                     /* 0x053B4C..0x053B50 tst.b $13ce(a5) ; bne.w $53a72 */
    push_long(m, r, 0x00053B5Au);                                      /* 0x053B54 jsr $86d00.l */
    r->pc = 0x00086D00u;
    return 0;
L_053B5A:
    push_long(m, r, 0x00053B60u);                                      /* 0x053B5A jsr $6f3f0.l */
    r->pc = 0x0006F3F0u;
    return 0;
L_053B60:
    push_long(m, r, 0x0006F582u);                                      /* 0x053B60 move.l #$6f582, -(a7) */
    push_word(m, r, 0x002Bu);                                          /* 0x053B66 move.w #$2b, -(a7) */
    push_long(m, r, 0x00053B6Eu);                                      /* 0x053B6A jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x053B6E addq.l #$6, a7 */
    goto L_053A88;                                                     /* 0x053B70 bra.w $53a88 */
L_053B74:
    wr16(m, a5 + 0x6362u, 0u);                                         /* 0x053B74 clr.w $6362(a5) */
    wr8(m, a5 + 0x13CAu, 0xFFu);                                       /* 0x053B78 move.b #$ff, $13ca(a5) */
    wr8(m, a5 + 0x13C9u, 0u);                                          /* 0x053B7E clr.b $13c9(a5) */
    r->a[0] = a5 + 0x138Cu;                                            /* 0x053B82 lea.l $138c(a5), a0 */
    r->a[1] = a5 + 0x1390u;                                            /* 0x053B86 lea.l $1390(a5), a1 */
    r->a[2] = a5 + 0x138Au;                                            /* 0x053B8A lea.l $138a(a5), a2 */
    r->a[3] = a5 + 0x138Eu;                                            /* 0x053B8E lea.l $138e(a5), a3 */
    goto L_053BB4;                                                     /* 0x053B92 bra.w $53bb4 */
L_053B96:
    wr16(m, a5 + 0x6363u, 0u);                                         /* 0x053B96 clr.w $6363(a5) */
    wr8(m, a5 + 0x13C9u, 0xFFu);                                       /* 0x053B9A move.b #$ff, $13c9(a5) */
    wr8(m, a5 + 0x13CAu, 0u);                                          /* 0x053BA0 clr.b $13ca(a5) */
    r->a[0] = a5 + 0x138Au;                                            /* 0x053BA4 lea.l $138a(a5), a0 */
    r->a[1] = a5 + 0x138Eu;                                            /* 0x053BA8 lea.l $138e(a5), a1 */
    r->a[2] = a5 + 0x138Cu;                                            /* 0x053BAC lea.l $138c(a5), a2 */
    r->a[3] = a5 + 0x1390u;                                            /* 0x053BB0 lea.l $1390(a5), a3 */
L_053BB4:
    push_long(m, r, r->a[3]);                                          /* 0x053BB4 movem.l a0-a3, -(a7) */
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, 0x00053BBEu);                                      /* 0x053BB8 jsr $55b2.l */
    if (Kk_0055B2(m, r) < 0) return -1;
    push_long(m, r, 0x00053BC4u);                                      /* 0x053BBE jsr $a974.l */
    r->pc = 0x0000A974u;
    return 0;
L_053BC4:
    wr8(m, a5 + 0x6316u, (uint8_t)(rd8(m, a5 + 0x6316u) | 0x1u));      /* 0x053BC4 bset.b #$0, $6316(a5) */
    push_word(m, r, 0x0001u);                                          /* 0x053BCA move.w #$1, -(a7) */
    push_long(m, r, 0x00053BD2u);                                      /* 0x053BCE jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_053BD2:
    r->a[7] += 2u;                                                     /* 0x053BD2 addq.l #$2, a7 */
    push_long(m, r, 0x00053BDAu);                                      /* 0x053BD4 jsr $a8fe.l */
    r->pc = 0x0000A8FEu;
    return 0;
L_053BDA:
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x053BDA movem.l (a7)+, a0-a3 */
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[7]); r->a[7] += 4u;
    { r->pc = 0x000536ACu; return 0; }                                 /* 0x053BDE bra.w $536ac */
L_053BE2:
    wr8(m, a5 + 0x13C9u, 0xFFu);                                       /* 0x053BE2 move.b #$ff, $13c9(a5) */
    wr8(m, a5 + 0x13CAu, 0xFFu);                                       /* 0x053BE8 move.b #$ff, $13ca(a5) */
    push_long(m, r, 0x00053BF4u);                                      /* 0x053BEE jsr $55b2.l */
    if (Kk_0055B2(m, r) < 0) return -1;
    push_long(m, r, 0x00053BFAu);                                      /* 0x053BF4 jsr $a974.l */
    r->pc = 0x0000A974u;
    return 0;
L_053BFA:
    wr8(m, a5 + 0x6316u, (uint8_t)(rd8(m, a5 + 0x6316u) | 0x1u));      /* 0x053BFA bset.b #$0, $6316(a5) */
    push_word(m, r, 0x0001u);                                          /* 0x053C00 move.w #$1, -(a7) */
    push_long(m, r, 0x00053C08u);                                      /* 0x053C04 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_053C08:
    r->a[7] += 2u;                                                     /* 0x053C08 addq.l #$2, a7 */
    push_long(m, r, 0x00053C10u);                                      /* 0x053C0A jsr $a8fe.l */
    r->pc = 0x0000A8FEu;
    return 0;
L_053C10:
    wr8(m, a5 + 0x6316u, (uint8_t)(rd8(m, a5 + 0x6316u) & ~0x4u));     /* 0x053C10 bclr.b #$2, $6316(a5) */
    r->a[0] = a5 + 0x138Au;                                            /* 0x053C16 lea.l $138a(a5), a0 */
    r->a[1] = a5 + 0x138Eu;                                            /* 0x053C1A lea.l $138e(a5), a1 */
    r->a[2] = a5 + 0x138Cu;                                            /* 0x053C1E lea.l $138c(a5), a2 */
    r->a[3] = a5 + 0x1390u;                                            /* 0x053C22 lea.l $1390(a5), a3 */
L_053C26:
    push_word(m, r, 0x0001u);                                          /* 0x053C26 move.w #$1, -(a7) */
    push_long(m, r, 0x00053C2Eu);                                      /* 0x053C2A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_053C2E:
    r->a[7] += 2u;                                                     /* 0x053C2E addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6316u) & 0x4u) != 0u) goto L_053C26;            /* 0x053C30..0x053C36 btst.b #$2, $6316(a5) ; bne.w $53c26 */
    if (rd16(m, a5 - 0x1E96u) != 0u) goto L_053C44;                    /* 0x053C3A..0x053C3E tst.w -$1e96(a5) ; bne.b $53c44 */
    push_long(m, r, 0x00053C44u);                                      /* 0x053C40 jsr $5414a(pc) */
    if (Kk_05414A(m, r) < 0) return -1;
L_053C44:
    if (rd8(m, a5 - 0x7EF4u) == 0u) goto L_053C86;                     /* 0x053C44..0x053C48 tst.b -$7ef4(a5) ; beq.w $53c86 */
    if ((rd8(m, a5 + 0x6316u) & 0x40u) == 0u) goto L_053C86;           /* 0x053C4C..0x053C52 btst.b #$6, $6316(a5) ; beq.w $53c86 */
    wr16(m, a5 - 0x1E96u, 0u);                                         /* 0x053C56 clr.w -$1e96(a5) */
    wr8(m, a5 + 0x13C9u, 0u);                                          /* 0x053C5A clr.b $13c9(a5) */
    wr8(m, a5 + 0x13CAu, 0u);                                          /* 0x053C5E clr.b $13ca(a5) */
    push_long(m, r, 0x00056748u);                                      /* 0x053C62 move.l #$56748, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x053C68 move.w #$3, -(a7) */
    push_long(m, r, 0x00053C70u);                                      /* 0x053C6C jsr $cdc.w */
    if (Kk_000CDC(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x053C70 addq.l #$6, a7 */
    push_long(m, r, 0x0005686Au);                                      /* 0x053C72 move.l #$5686a, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x053C78 move.w #$3, -(a7) */
    push_long(m, r, 0x00053C80u);                                      /* 0x053C7C jsr $cdc.w */
    if (Kk_000CDC(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x053C80 addq.l #$6, a7 */
    goto L_053C94;                                                     /* 0x053C82 bra.w $53c94 */
L_053C86:
    if ((rd8(m, a5 + 0x6316u) & 0x80u) != 0u) goto L_053D16;           /* 0x053C86..0x053C8C btst.b #$7, $6316(a5) ; bne.w $53d16 */
    goto L_053C26;                                                     /* 0x053C90 bra.w $53c26 */
L_053C94:
    push_word(m, r, 0x0001u);                                          /* 0x053C94 move.w #$1, -(a7) */
    push_long(m, r, 0x00053C9Cu);                                      /* 0x053C98 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_053C9C:
    r->a[7] += 2u;                                                     /* 0x053C9C addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6316u) & 0x4u) != 0u) goto L_053C94;            /* 0x053C9E..0x053CA4 btst.b #$2, $6316(a5) ; bne.w $53c94 */
    push_long(m, r, 0x00053CACu);                                      /* 0x053CA8 jsr $54248(pc) */
    if (Kk_054248(m, r) < 0) return -1;
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | rd8(m, a5 + 0x139Fu);          /* 0x053CAC..0x053CB0 move.b $139f(a5), d7 ; beq.w $53cda */
    if ((uint8_t)r->d[7] == 0u) goto L_053CDA;
    r->a[4] = a5 + 0x6335u;                                            /* 0x053CB4 lea.l $6335(a5), a4 */
    wr16(m, r->a[4], 0x0000u);                                         /* 0x053CB8 move.w #$0, (a4) */
    r->a[0] = a5 + 0x138Au;                                            /* 0x053CBC lea.l $138a(a5), a0 */
    r->a[1] = a5 + 0x138Eu;                                            /* 0x053CC0 lea.l $138e(a5), a1 */
    r->a[2] = a5 + 0x138Cu;                                            /* 0x053CC4 lea.l $138c(a5), a2 */
    r->a[3] = a5 + 0x1390u;                                            /* 0x053CC8 lea.l $1390(a5), a3 */
    wr8(m, a5 + 0x6316u, (uint8_t)(rd8(m, a5 + 0x6316u) | 0x20u));     /* 0x053CCC bset.b #$5, $6316(a5) */
    wr16(m, a5 - 0x1E96u, 0u);                                         /* 0x053CD2 clr.w -$1e96(a5) */
    goto L_053DC8;                                                     /* 0x053CD6 bra.w $53dc8 */
L_053CDA:
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | rd8(m, a5 + 0x13A1u);          /* 0x053CDA..0x053CDE move.b $13a1(a5), d7 ; beq.w $53d08 */
    if ((uint8_t)r->d[7] == 0u) goto L_053D08;
    r->a[4] = a5 + 0x6335u;                                            /* 0x053CE2 lea.l $6335(a5), a4 */
    wr16(m, r->a[4], 0x0001u);                                         /* 0x053CE6 move.w #$1, (a4) */
    r->a[0] = a5 + 0x138Cu;                                            /* 0x053CEA lea.l $138c(a5), a0 */
    r->a[1] = a5 + 0x1390u;                                            /* 0x053CEE lea.l $1390(a5), a1 */
    r->a[2] = a5 + 0x138Au;                                            /* 0x053CF2 lea.l $138a(a5), a2 */
    r->a[3] = a5 + 0x138Eu;                                            /* 0x053CF6 lea.l $138e(a5), a3 */
    wr8(m, a5 + 0x6316u, (uint8_t)(rd8(m, a5 + 0x6316u) | 0x20u));     /* 0x053CFA bset.b #$5, $6316(a5) */
    wr16(m, a5 - 0x1E96u, 0u);                                         /* 0x053D00 clr.w -$1e96(a5) */
    goto L_053DC8;                                                     /* 0x053D04 bra.w $53dc8 */
L_053D08:
    if ((rd8(m, a5 + 0x6316u) & 0x8u) != 0u) goto L_053D16;            /* 0x053D08..0x053D0E btst.b #$3, $6316(a5) ; bne.w $53d16 */
    goto L_053C94;                                                     /* 0x053D12 bra.w $53c94 */
L_053D16:
    wr8(m, a5 + 0x13C9u, 0xFFu);                                       /* 0x053D16 move.b #$ff, $13c9(a5) */
    wr8(m, a5 + 0x13CAu, 0xFFu);                                       /* 0x053D1C move.b #$ff, $13ca(a5) */
    push_long(m, r, 0x00053D26u);                                      /* 0x053D22 jsr $541a8(pc) */
    if (Kk_0541A8(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x053D26 move.w #$1, -(a7) */
    push_long(m, r, 0x00053D2Eu);                                      /* 0x053D2A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_053D2E:
    r->a[7] += 2u;                                                     /* 0x053D2E addq.l #$2, a7 */
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | rd8(m, a5 + 0x139Fu);          /* 0x053D30..0x053D34 move.b $139f(a5), d7 ; beq.w $53d5e */
    if ((uint8_t)r->d[7] == 0u) goto L_053D5E;
    r->a[4] = a5 + 0x6335u;                                            /* 0x053D38 lea.l $6335(a5), a4 */
    wr16(m, r->a[4], 0x0000u);                                         /* 0x053D3C move.w #$0, (a4) */
    r->a[0] = a5 + 0x138Au;                                            /* 0x053D40 lea.l $138a(a5), a0 */
    r->a[1] = a5 + 0x138Eu;                                            /* 0x053D44 lea.l $138e(a5), a1 */
    r->a[2] = a5 + 0x138Cu;                                            /* 0x053D48 lea.l $138c(a5), a2 */
    r->a[3] = a5 + 0x1390u;                                            /* 0x053D4C lea.l $1390(a5), a3 */
    wr8(m, a5 + 0x6316u, (uint8_t)(rd8(m, a5 + 0x6316u) | 0x20u));     /* 0x053D50 bset.b #$5, $6316(a5) */
    wr16(m, a5 - 0x1E96u, 0u);                                         /* 0x053D56 clr.w -$1e96(a5) */
    goto L_053DC8;                                                     /* 0x053D5A bra.w $53dc8 */
L_053D5E:
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | rd8(m, a5 + 0x13A1u);          /* 0x053D5E..0x053D62 move.b $13a1(a5), d7 ; beq.w $53d8c */
    if ((uint8_t)r->d[7] == 0u) goto L_053D8C;
    r->a[4] = a5 + 0x6335u;                                            /* 0x053D66 lea.l $6335(a5), a4 */
    wr16(m, r->a[4], 0x0001u);                                         /* 0x053D6A move.w #$1, (a4) */
    r->a[0] = a5 + 0x138Cu;                                            /* 0x053D6E lea.l $138c(a5), a0 */
    r->a[1] = a5 + 0x1390u;                                            /* 0x053D72 lea.l $1390(a5), a1 */
    r->a[2] = a5 + 0x138Au;                                            /* 0x053D76 lea.l $138a(a5), a2 */
    r->a[3] = a5 + 0x138Eu;                                            /* 0x053D7A lea.l $138e(a5), a3 */
    wr8(m, a5 + 0x6316u, (uint8_t)(rd8(m, a5 + 0x6316u) | 0x20u));     /* 0x053D7E bset.b #$5, $6316(a5) */
    wr16(m, a5 - 0x1E96u, 0u);                                         /* 0x053D84 clr.w -$1e96(a5) */
    goto L_053DC8;                                                     /* 0x053D88 bra.w $53dc8 */
L_053D8C:
    wr8(m, a5 + 0x13CFu, 0u);                                          /* 0x053D8C sf.b $13cf(a5) */
    goto L_053FCC;                                                     /* 0x053D90 bra.w $53fcc */
L_053D94:
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | 0x00u;                         /* 0x053D94 move.b #$0, d7 */
    if (r->a[2] == 0x0041138Au) goto L_053DA2;                         /* 0x053D98..0x053D9E cmpa.l #$41138a, a2 ; beq.b $53da2 */
    goto L_053DA8;                                                     /* 0x053DA0 bra.b $53da8 */
L_053DA2:
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | rd8(m, a5 + 0x139Fu);          /* 0x053DA2 move.b $139f(a5), d7 */
    goto L_053DAC;                                                     /* 0x053DA6 bra.b $53dac */
L_053DA8:
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | rd8(m, a5 + 0x13A1u);          /* 0x053DA8 move.b $13a1(a5), d7 */
L_053DAC:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x053DAC rts  */
    return 0;
L_053DAE:
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | 0x00u;                         /* 0x053DAE move.b #$0, d7 */
    if (r->a[0] == 0x0041138Au) goto L_053DBC;                         /* 0x053DB2..0x053DB8 cmpa.l #$41138a, a0 ; beq.b $53dbc */
    goto L_053DC2;                                                     /* 0x053DBA bra.b $53dc2 */
L_053DBC:
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | rd8(m, a5 + 0x139Fu);          /* 0x053DBC move.b $139f(a5), d7 */
    goto L_053DC6;                                                     /* 0x053DC0 bra.b $53dc6 */
L_053DC2:
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | rd8(m, a5 + 0x13A1u);          /* 0x053DC2 move.b $13a1(a5), d7 */
L_053DC6:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x053DC6 rts  */
    return 0;
L_053DC8:
    wr8(m, a5 + 0x13CEu, 0xFFu);                                       /* 0x053DC8 st.b $13ce(a5) */
    push_word(m, r, 0x0001u);                                          /* 0x053DCC move.w #$1, -(a7) */
    push_long(m, r, 0x00053DD4u);                                      /* 0x053DD0 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_053DD4:
    r->a[7] += 2u;                                                     /* 0x053DD4 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6316u) & 0x4u) != 0u) goto L_053DC8;            /* 0x053DD6..0x053DDC btst.b #$2, $6316(a5) ; bne.w $53dc8 */
    push_long(m, r, 0x00053DE4u);                                      /* 0x053DE0 jsr $5414a(pc) */
    if (Kk_05414A(m, r) < 0) return -1;
    push_long(m, r, 0x00053DE8u);                                      /* 0x053DE4..0x053DE8 jsr $53d94(pc) ; bne.w $53f06 */
    if (Kk_053D94(m, r) < 0) return -1;
    if ((uint8_t)r->d[7] != 0u) goto L_053F06;
    if ((rd8(m, a5 + 0x6316u) & 0x80u) != 0u) goto L_053DFA;           /* 0x053DEC..0x053DF2 btst.b #$7, $6316(a5) ; bne.w $53dfa */
    goto L_053DC8;                                                     /* 0x053DF6 bra.w $53dc8 */
L_053DFA:
    push_long(m, r, r->a[2]);                                          /* 0x053DFA movem.l a2, -(a7) */
    push_long(m, r, 0x00053E04u);                                      /* 0x053DFE jsr $55b2.l */
    if (Kk_0055B2(m, r) < 0) return -1;
    push_long(m, r, 0x00053E0Au);                                      /* 0x053E04 jsr $a974.l */
    r->pc = 0x0000A974u;
    return 0;
L_053E0A:
    r->a[2] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x053E0A movem.l (a7)+, a2 */
    if (r->a[2] != 0x0041138Au) goto L_053E2E;                         /* 0x053E0E..0x053E14 cmpa.l #$41138a, a2 ; bne.b $53e2e */
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | rd8(m, a5 + 0x139Fu);          /* 0x053E16..0x053E1A move.b $139f(a5), d7 ; bne.w $53e4a */
    if ((uint8_t)r->d[7] != 0u) goto L_053E4A;
    wr8(m, a5 + 0x13CFu, 0xFFu);                                       /* 0x053E1E st.b $13cf(a5) */
    push_word(m, r, 0x0011u);                                          /* 0x053E22 move.w #$11, -(a7) */
    push_long(m, r, 0x00053E2Au);                                      /* 0x053E26 jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x053E2A addq.l #$2, a7 */
    goto L_053E4A;                                                     /* 0x053E2C bra.b $53e4a */
L_053E2E:
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | rd8(m, a5 + 0x13A1u);          /* 0x053E2E..0x053E32 move.b $13a1(a5), d7 ; bne.w $53e4a */
    if ((uint8_t)r->d[7] != 0u) goto L_053E4A;
    if (rd8(m, a5 - 0x7EF5u) != 0u) goto L_053E4A;                     /* 0x053E36..0x053E3A tst.b -$7ef5(a5) ; bne.b $53e4a */
    wr8(m, a5 + 0x13CFu, 0xFFu);                                       /* 0x053E3C st.b $13cf(a5) */
    push_word(m, r, 0x0012u);                                          /* 0x053E40 move.w #$12, -(a7) */
    push_long(m, r, 0x00053E48u);                                      /* 0x053E44 jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x053E48 addq.l #$2, a7 */
L_053E4A:
    goto L_053F86;                                                     /* 0x053E4A bra.w $53f86 */
L_053E4E:
    wr8(m, a5 + 0x13CFu, 0u);                                          /* 0x053E4E sf.b $13cf(a5) */
    wr8(m, a5 + 0x13CEu, 0xFFu);                                       /* 0x053E52 st.b $13ce(a5) */
    wr16(m, a5 - 0x1E96u, 0u);                                         /* 0x053E56 clr.w -$1e96(a5) */
L_053E5A:
    push_word(m, r, 0x0001u);                                          /* 0x053E5A move.w #$1, -(a7) */
    push_long(m, r, 0x00053E62u);                                      /* 0x053E5E jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_053E62:
    r->a[7] += 2u;                                                     /* 0x053E62 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6316u) & 0x80u) != 0u) { r->pc = 0x00053588u; return 0; } /* 0x053E64..0x053E6A btst.b #$7, $6316(a5) ; bne.w $53588 */
    if ((rd8(m, a5 + 0x6316u) & 0x4u) != 0u) goto L_053E5A;            /* 0x053E6E..0x053E74 btst.b #$2, $6316(a5) ; bne.w $53e5a */
    push_long(m, r, 0x00053E7Cu);                                      /* 0x053E78 jsr $5414a(pc) */
    if (Kk_05414A(m, r) < 0) return -1;
    push_long(m, r, 0x00053E80u);                                      /* 0x053E7C..0x053E80 jsr $53d94(pc) ; bne.w $53f06 */
    if (Kk_053D94(m, r) < 0) return -1;
    if ((uint8_t)r->d[7] != 0u) goto L_053F06;
    goto L_053E5A;                                                     /* 0x053E84 bra.w $53e5a */
L_053E88:
    wr16(m, a5 - 0x1E96u, 0u);                                         /* 0x053E88 clr.w -$1e96(a5) */
L_053E8C:
    push_word(m, r, 0x0001u);                                          /* 0x053E8C move.w #$1, -(a7) */
    push_long(m, r, 0x00053E94u);                                      /* 0x053E90 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_053E94:
    r->a[7] += 2u;                                                     /* 0x053E94 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6316u) & 0x80u) != 0u) goto L_053F30;           /* 0x053E96..0x053E9C btst.b #$7, $6316(a5) ; bne.w $53f30 */
    if ((rd8(m, a5 + 0x6317u) & 0x1u) != 0u) goto L_053F30;            /* 0x053EA0..0x053EA6 btst.b #$0, $6317(a5) ; bne.w $53f30 */
    if ((rd8(m, a5 + 0x6316u) & 0x4u) != 0u) goto L_053EB8;            /* 0x053EAA..0x053EB0 btst.b #$2, $6316(a5) ; bne.w $53eb8 */
    push_long(m, r, 0x00053EB8u);                                      /* 0x053EB4 jsr $5414a(pc) */
    if (Kk_05414A(m, r) < 0) return -1;
L_053EB8:
    goto L_053E8C;                                                     /* 0x053EB8 bra.w $53e8c */
L_053EBC:
    if (r->a[2] != 0x0041138Au) goto L_053ED4;                         /* 0x053EBC..0x053EC2 cmpa.l #$41138a, a2 ; bne.w $53ed4 */
    push_word(m, r, 0x0011u);                                          /* 0x053EC6 move.w #$11, -(a7) */
    push_long(m, r, 0x00053ECEu);                                      /* 0x053ECA jsr $b98.w */
    if (Kk_000B98(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x053ECE addq.l #$2, a7 */
    goto L_053EDE;                                                     /* 0x053ED0 bra.w $53ede */
L_053ED4:
    push_word(m, r, 0x0012u);                                          /* 0x053ED4 move.w #$12, -(a7) */
    push_long(m, r, 0x00053EDCu);                                      /* 0x053ED8 jsr $b98.w */
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x053EDC addq.l #$2, a7 */
L_053EDE:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x053EDE rts  */
    return 0;
L_053EE0:
    wr8(m, a5 + 0x13CFu, 0u);                                          /* 0x053EE0 sf.b $13cf(a5) */
    wr16(m, a5 - 0x1E96u, 0u);                                         /* 0x053EE4 clr.w -$1e96(a5) */
    wr8(m, a5 + 0x631Au, (uint8_t)(rd8(m, a5 + 0x631Au) | 0x10u));     /* 0x053EE8 bset.b #$4, $631a(a5) */
    push_word(m, r, 0x0002u);                                          /* 0x053EEE move.w #$2, -(a7) */
    push_long(m, r, 0x00053EF6u);                                      /* 0x053EF2 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_053EF6:
    r->a[7] += 2u;                                                     /* 0x053EF6 addq.l #$2, a7 */
    push_long(m, r, 0x00053EFCu);                                      /* 0x053EF8 jsr $55382(pc) */
    if (Kk_055382(m, r) < 0) return -1;
    push_long(m, r, 0x00053F02u);                                      /* 0x053EFC jsr $532c.l */
    r->pc = 0x0000532Cu;
    return 0;
L_053F02:
    { r->pc = 0x00053588u; return 0; }                                 /* 0x053F02 bra.w $53588 */
L_053F06:
    wr8(m, a5 + 0x13CFu, 0u);                                          /* 0x053F06 sf.b $13cf(a5) */
L_053F0A:
    push_word(m, r, 0x0001u);                                          /* 0x053F0A move.w #$1, -(a7) */
    push_long(m, r, 0x00053F12u);                                      /* 0x053F0E jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_053F12:
    r->a[7] += 2u;                                                     /* 0x053F12 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6316u) & 0x80u) != 0u) { r->pc = 0x00053588u; return 0; } /* 0x053F14..0x053F1A btst.b #$7, $6316(a5) ; bne.w $53588 */
    if ((rd8(m, a5 + 0x6316u) & 0x4u) != 0u) goto L_053F0A;            /* 0x053F1E..0x053F24 btst.b #$2, $6316(a5) ; bne.w $53f0a */
    push_long(m, r, 0x00053F2Cu);                                      /* 0x053F28 jsr $5414a(pc) */
    if (Kk_05414A(m, r) < 0) return -1;
    goto L_053F0A;                                                     /* 0x053F2C bra.w $53f0a */
L_053F30:
    wr8(m, a5 + 0x13CEu, 0xFFu);                                       /* 0x053F30 st.b $13ce(a5) */
    push_long(m, r, r->a[2]);                                          /* 0x053F34 movem.l a2, -(a7) */
    push_long(m, r, 0x00053F3Cu);                                      /* 0x053F38 jsr $56c4c(pc) */
    if (Kk_056C4C(m, r) < 0) return -1;
    push_long(m, r, 0x00053F42u);                                      /* 0x053F3C jsr $55b2.l */
    if (Kk_0055B2(m, r) < 0) return -1;
    push_long(m, r, 0x00053F48u);                                      /* 0x053F42 jsr $a974.l */
    r->pc = 0x0000A974u;
    return 0;
L_053F48:
    r->a[2] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x053F48 movem.l (a7)+, a2 */
    if (r->a[2] == 0x0041138Au) goto L_053F6A;                         /* 0x053F4C..0x053F52 cmpa.l #$41138a, a2 ; beq.b $53f6a */
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | rd8(m, a5 + 0x139Fu);          /* 0x053F54..0x053F58 move.b $139f(a5), d7 ; bne.w $53f86 */
    if ((uint8_t)r->d[7] != 0u) goto L_053F86;
    wr8(m, a5 + 0x13CFu, 0xFFu);                                       /* 0x053F5C st.b $13cf(a5) */
    push_word(m, r, 0x0011u);                                          /* 0x053F60 move.w #$11, -(a7) */
    push_long(m, r, 0x00053F68u);                                      /* 0x053F64 jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x053F68 addq.l #$2, a7 */
L_053F6A:
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | rd8(m, a5 + 0x13A1u);          /* 0x053F6A..0x053F6E move.b $13a1(a5), d7 ; bne.w $53f86 */
    if ((uint8_t)r->d[7] != 0u) goto L_053F86;
    if (rd8(m, a5 - 0x7EF5u) != 0u) goto L_053F86;                     /* 0x053F72..0x053F76 tst.b -$7ef5(a5) ; bne.b $53f86 */
    wr8(m, a5 + 0x13CFu, 0xFFu);                                       /* 0x053F78 st.b $13cf(a5) */
    push_word(m, r, 0x0012u);                                          /* 0x053F7C move.w #$12, -(a7) */
    push_long(m, r, 0x00053F84u);                                      /* 0x053F80 jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x053F84 addq.l #$2, a7 */
L_053F86:
    push_word(m, r, 0x003Bu);                                          /* 0x053F86 move.w #$3b, -(a7) */
    push_long(m, r, 0x00053F8Eu);                                      /* 0x053F8A jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x053F8E addq.l #$2, a7 */
    push_word(m, r, 0x003Cu);                                          /* 0x053F90 move.w #$3c, -(a7) */
    push_long(m, r, 0x00053F98u);                                      /* 0x053F94 jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x053F98 addq.l #$2, a7 */
    push_word(m, r, 0x003Du);                                          /* 0x053F9A move.w #$3d, -(a7) */
    push_long(m, r, 0x00053FA2u);                                      /* 0x053F9E jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x053FA2 addq.l #$2, a7 */
    push_word(m, r, 0x003Eu);                                          /* 0x053FA4 move.w #$3e, -(a7) */
    push_long(m, r, 0x00053FACu);                                      /* 0x053FA8 jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x053FAC addq.l #$2, a7 */
    push_word(m, r, 0x0003u);                                          /* 0x053FAE move.w #$3, -(a7) */
    push_long(m, r, 0x00053FB6u);                                      /* 0x053FB2 jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x053FB6 addq.l #$2, a7 */
    wr8(m, a5 + 0x6316u, (uint8_t)(rd8(m, a5 + 0x6316u) | 0x2u));      /* 0x053FB8 bset.b #$1, $6316(a5) */
    push_word(m, r, 0x0003u);                                          /* 0x053FBE move.w #$3, -(a7) */
    push_long(m, r, 0x00053FC6u);                                      /* 0x053FC2 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_053FC6:
    r->a[7] += 2u;                                                     /* 0x053FC6 addq.l #$2, a7 */
    { r->pc = 0x000535DAu; return 0; }                                 /* 0x053FC8 bra.w $535da */
L_053FCC:
    wr8(m, a5 + 0x139Eu, 0u);                                          /* 0x053FCC clr.b $139e(a5) */
    wr8(m, a5 + 0x13A0u, 0u);                                          /* 0x053FD0 clr.b $13a0(a5) */
    push_word(m, r, 0x0011u);                                          /* 0x053FD4 move.w #$11, -(a7) */
    push_long(m, r, 0x00053FDCu);                                      /* 0x053FD8 jsr $b98.w */
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x053FDC addq.l #$2, a7 */
    push_word(m, r, 0x0012u);                                          /* 0x053FDE move.w #$12, -(a7) */
    push_long(m, r, 0x00053FE6u);                                      /* 0x053FE2 jsr $b98.w */
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x053FE6 addq.l #$2, a7 */
    push_long(m, r, 0x00053FEEu);                                      /* 0x053FE8 jsr $25da.l */
    if (Kk_0025DA(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x053FEE move.w #$1, -(a7) */
    push_long(m, r, 0x00053FF6u);                                      /* 0x053FF2 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_053FF6:
    r->a[7] += 2u;                                                     /* 0x053FF6 addq.l #$2, a7 */
    wr8(m, a5 + 0x6318u, (uint8_t)(rd8(m, a5 + 0x6318u) | 0x80u));     /* 0x053FF8 bset.b #$7, $6318(a5) */
    push_long(m, r, 0x00054002u);                                      /* 0x053FFE jsr $54168(pc) */
    if (Kk_054168(m, r) < 0) return -1;
    push_long(m, r, 0x00054006u);                                      /* 0x054002 jsr $55450(pc) */
    if (Kk_055450(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x054006 move.w #$1, -(a7) */
    push_long(m, r, 0x0005400Eu);                                      /* 0x05400A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05400E:
    r->a[7] += 2u;                                                     /* 0x05400E addq.l #$2, a7 */
    push_long(m, r, 0x00054014u);                                      /* 0x054010 jsr $56c14(pc) */
    if (Kk_056C14(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0xFFFFu) goto L_054038;                   /* 0x054014..0x054018 cmpi.w #$ffff, d0 ; beq.b $54038 */
    wr8(m, a5 + 0x631Au, (uint8_t)(rd8(m, a5 + 0x631Au) | 0x2u));      /* 0x05401A bset.b #$1, $631a(a5) */
    wr32(m, 0x0040811Cu, 0u);                                          /* 0x054020 clr.l $40811c.l */
    wr32(m, 0x00408114u, 0u);                                          /* 0x054026 clr.l $408114.l */
    push_long(m, r, 0x00054032u);                                      /* 0x05402C jsr $6e56a.l */
    r->pc = 0x0006E56Au;
    return 0;
L_054032:
    wr8(m, a5 + 0x631Au, (uint8_t)(rd8(m, a5 + 0x631Au) & ~0x2u));     /* 0x054032 bclr.b #$1, $631a(a5) */
L_054038:
    wr8(m, a5 + 0x631Au, (uint8_t)(rd8(m, a5 + 0x631Au) | 0x1u));      /* 0x054038 bset.b #$0, $631a(a5) */
    push_long(m, r, 0x00054042u);                                      /* 0x05403E jsr $56058(pc) */
    if (Kk_056058(m, r) < 0) return -1;
    push_long(m, r, 0x00054046u);                                      /* 0x054042 jsr $56c4c(pc) */
    if (Kk_056C4C(m, r) < 0) return -1;
    push_long(m, r, 0x00056006u);                                      /* 0x054046 move.l #$56006, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x05404C move.w #$3, -(a7) */
    push_long(m, r, 0x00054054u);                                      /* 0x054050 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x054054 addq.l #$6, a7 */
    push_word(m, r, 0x0010u);                                          /* 0x054056 move.w #$10, -(a7) */
    push_long(m, r, 0x0005405Eu);                                      /* 0x05405A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05405E:
    r->a[7] += 2u;                                                     /* 0x05405E addq.l #$2, a7 */
    push_long(m, r, 0x00054064u);                                      /* 0x054060 jsr $56c6c(pc) */
    if (Kk_056C6C(m, r) < 0) return -1;
    push_long(m, r, 0x000540CAu);                                      /* 0x054064 move.l #$540ca, -(a7) */
    push_word(m, r, 0x002Bu);                                          /* 0x05406A move.w #$2b, -(a7) */
    push_long(m, r, 0x00054072u);                                      /* 0x05406E jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x054072 addq.l #$6, a7 */
    push_word(m, r, 0x0001u);                                          /* 0x054074 move.w #$1, -(a7) */
    push_long(m, r, 0x0005407Cu);                                      /* 0x054078 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05407C:
    r->a[7] += 2u;                                                     /* 0x05407C addq.l #$2, a7 */
    if (rd16(m, a5 - 0x1E8Cu) == 0u) goto L_054098;                    /* 0x05407E..0x054082 tst.w -$1e8c(a5) ; beq.b $54098 */
L_054084:
    push_word(m, r, 0x0001u);                                          /* 0x054084 move.w #$1, -(a7) */
    push_long(m, r, 0x0005408Cu);                                      /* 0x054088 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05408C:
    r->a[7] += 2u;                                                     /* 0x05408C addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x631Au) & 0x20u) != 0u) goto L_054084;           /* 0x05408E..0x054094 btst.b #$5, $631a(a5) ; bne.b $54084 */
    goto L_0540A8;                                                     /* 0x054096 bra.b $540a8 */
L_054098:
    wr8(m, a5 + 0x13C6u, 0x01u);                                       /* 0x054098 move.b #$1, $13c6(a5) */
    push_word(m, r, 0x00F0u);                                          /* 0x05409E move.w #$f0, -(a7) */
    push_long(m, r, 0x000540A6u);                                      /* 0x0540A2 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0540A6:
    r->a[7] += 2u;                                                     /* 0x0540A6 addq.l #$2, a7 */
L_0540A8:
    push_word(m, r, 0x002Bu);                                          /* 0x0540A8 move.w #$2b, -(a7) */
    push_long(m, r, 0x000540B0u);                                      /* 0x0540AC jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->pc = 0x000540B0u;                                               /* goes on at the return address, kk_0540B0 */
    return 0;
}
