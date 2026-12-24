/* ROM 0x05469E: story match against the last rival, task body (goes on from 0x054356): closes the curtain, name plate, continue wait, 0x05482A result */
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


int Kk_05469E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0546F4u: goto L_0546F4;
    case 0x0005469Eu: goto L_05469E;
    case 0x000546A2u: goto L_0546A2;
    case 0x000546AAu: goto L_0546AA;
    case 0x000546CCu: goto L_0546CC;
    case 0x000546D8u: goto L_0546D8;
    case 0x000546E6u: goto L_0546E6;
    case 0x00054736u: goto L_054736;
    case 0x00054752u: goto L_054752;
    case 0x00054760u: goto L_054760;
    case 0x00054778u: goto L_054778;
    case 0x00054790u: goto L_054790;
    case 0x000547B6u: goto L_0547B6;
    case 0x000547CAu: goto L_0547CA;
    case 0x000547E0u: goto L_0547E0;
    case 0x000547F8u: goto L_0547F8;
    case 0x00054808u: goto L_054808;
    case 0x00054820u: goto L_054820;
    case 0x00054838u: goto L_054838;
    case 0x00054880u: goto L_054880;
    case 0x0005488Au: goto L_05488A;
    case 0x000548B0u: goto L_0548B0;
    case 0x000548CCu: goto L_0548CC;
    case 0x000548DCu: goto L_0548DC;
    case 0x000548E8u: goto L_0548E8;
    case 0x0005490Au: goto L_05490A;
    default: return -1;
    }

L_05469E:
    push_long(m, r, 0x000546A2u);                                      /* 0x05469E jsr $559f8(pc) */
    r->pc = 0x000559F8u;
    return 0;
L_0546A2:
    push_word(m, r, 0x0008u);                                          /* 0x0546A2 move.w #$8, -(a7) */
    push_long(m, r, 0x000546AAu);                                      /* 0x0546A6 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0546AA:
    r->a[7] += 2u;                                                     /* 0x0546AA addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], 0xFF03u);                              /* 0x0546AC move.w #$ff03, d0 */
    push_long(m, r, 0x000546B6u);                                      /* 0x0546B0 jsr $5c3f8.l */
    r->pc = 0x0005C3F8u;
    if (Kk_05C3F8(m, r) < 0) return -1;
L_0546B6:
    r->d[0] = set_word(r->d[0], 0x0003u);                              /* 0x0546B6 move.w #$3, d0 */
    push_long(m, r, 0x000546C0u);                                      /* 0x0546BA..0x0546C0 jsr $5c3f8.l ; bmi.w $546d2 */
    r->pc = 0x0005C3F8u;
    if (Kk_05C3F8(m, r) < 0) return -1;
    if ((int32_t)rd32(m, a5 + 0x672Au) < 0) goto L_0546D2;
    push_word(m, r, 0x0001u);                                          /* 0x0546C4 move.w #$1, -(a7) */
    push_long(m, r, 0x000546CCu);                                      /* 0x0546C8 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0546CC:
    r->a[7] += 2u;                                                     /* 0x0546CC addq.l #$2, a7 */
    goto L_0546B6;                                                     /* 0x0546CE bra.w $546b6 */
L_0546D2:
    push_long(m, r, 0x000546D8u);                                      /* 0x0546D2 jsr $5539e.l */
    r->pc = 0x0005539Eu;
    return 0;
L_0546D8:
    wr16(m, a5 - 0x7EBCu, 0x0078u);                                    /* 0x0546D8 move.w #$78, -$7ebc(a5) */
    r->d[0] = set_word(r->d[0], 0x0001u);                              /* 0x0546DE move.w #$1, d0 */
    push_long(m, r, 0x000546E6u);                                      /* 0x0546E2 jsr $56324(pc) */
    r->pc = 0x00056324u;
    return 0;
L_0546E6:
    r->a[0] = a5 + 0x33CCu;                                            /* 0x0546E6 lea.l $33cc(a5), a0 */
    r->a[1] = a5 + 0x31CCu;                                            /* 0x0546EA lea.l $31cc(a5), a1 */
    push_long(m, r, 0x000546F4u);                                      /* 0x0546EE jsr $561f4.l */
    if (Kk_0561F4(m, r) < 0) return -1;
L_0546F4:
    r->a[0] = a5 + 0x6335u;                                            /* 0x0546F4 lea.l $6335(a5), a0 */
    wr16(m, r->a[0] + 0x3u, (uint16_t)r->d[0]);                        /* 0x0546F8 move.w d0, $3(a0) */
    wr16(m, a5 + 0x6364u, 0x020Au);                                    /* 0x0546FC move.w #$20a, $6364(a5) */
    push_word(m, r, rd16(m, a5 + 0x6364u));                            /* 0x054702 move.w $6364(a5), -(a7) */
    push_long(m, r, 0x0005470Cu);                                      /* 0x054706 jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x05470C addq.l #$2, a7 */
    push_long(m, r, 0x00056ADEu);                                      /* 0x05470E move.l #$56ade, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x054714 move.w #$3, -(a7) */
    push_long(m, r, 0x0005471Cu);                                      /* 0x054718 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x05471C addq.l #$6, a7 */
    push_long(m, r, 0x00055264u);                                      /* 0x05471E move.l #$55264, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x054724 move.w #$3, -(a7) */
    push_long(m, r, 0x0005472Cu);                                      /* 0x054728 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x05472C addq.l #$6, a7 */
L_05472E:
    push_word(m, r, 0x0001u);                                          /* 0x05472E move.w #$1, -(a7) */
    push_long(m, r, 0x00054736u);                                      /* 0x054732 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_054736:
    r->a[7] += 2u;                                                     /* 0x054736 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x631Au) & 0x8u) != 0u) goto L_054744;            /* 0x054738..0x05473E btst.b #$3, $631a(a5) ; bne.b $54744 */
    goto L_05472E;                                                     /* 0x054740 bra.w $5472e */
L_054744:
    r->a[0] = a5 + 0x6335u;                                            /* 0x054744 lea.l $6335(a5), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 0x3u));              /* 0x054748 move.w $3(a0), d0 */
    push_long(m, r, 0x00054752u);                                      /* 0x05474C jsr $5c6d8.l */
    r->pc = 0x0005C6D8u;
    return 0;
L_054752:
    if ((int16_t)r->d[0] < 0) goto L_054766;                           /* 0x054752..0x054754 tst.w d0 ; bmi.w $54766 */
    push_word(m, r, 0x0001u);                                          /* 0x054758 move.w #$1, -(a7) */
    push_long(m, r, 0x00054760u);                                      /* 0x05475C jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_054760:
    r->a[7] += 2u;                                                     /* 0x054760 addq.l #$2, a7 */
    goto L_054744;                                                     /* 0x054762 bra.w $54744 */
L_054766:
    r->d[0] = set_word(r->d[0], 0xFF03u);                              /* 0x054766 move.w #$ff03, d0 */
    push_long(m, r, 0x00054770u);                                      /* 0x05476A jsr $5c3f8.l */
    r->pc = 0x0005C3F8u;
    if (Kk_05C3F8(m, r) < 0) return -1;
    push_word(m, r, 0x0008u);                                          /* 0x054770 move.w #$8, -(a7) */
    push_long(m, r, 0x00054778u);                                      /* 0x054774 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_054778:
    r->a[7] += 2u;                                                     /* 0x054778 addq.l #$2, a7 */
L_05477A:
    r->d[0] = set_word(r->d[0], 0x0003u);                              /* 0x05477A move.w #$3, d0 */
    push_long(m, r, 0x00054784u);                                      /* 0x05477E..0x054784 jsr $5c3f8.l ; bmi.w $54796 */
    r->pc = 0x0005C3F8u;
    if (Kk_05C3F8(m, r) < 0) return -1;
    if ((int32_t)rd32(m, a5 + 0x672Au) < 0) goto L_054796;
    push_word(m, r, 0x0001u);                                          /* 0x054788 move.w #$1, -(a7) */
    push_long(m, r, 0x00054790u);                                      /* 0x05478C jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_054790:
    r->a[7] += 2u;                                                     /* 0x054790 addq.l #$2, a7 */
    goto L_05477A;                                                     /* 0x054792 bra.w $5477a */
L_054796:
    if (rd8(m, a5 - 0x7EF4u) == 0u) goto L_0547A6;                     /* 0x054796..0x05479A tst.b -$7ef4(a5) ; beq.b $547a6 */
    wr8(m, a5 + 0x6316u, (uint8_t)(rd8(m, a5 + 0x6316u) | 0x40u));     /* 0x05479C bset.b #$6, $6316(a5) */
    wr8(m, a5 + 0x13CFu, 0xFFu);                                       /* 0x0547A2 st.b $13cf(a5) */
L_0547A6:
    push_word(m, r, 0x003Cu);                                          /* 0x0547A6 move.w #$3c, -(a7) */
    push_long(m, r, 0x000547AEu);                                      /* 0x0547AA jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x0547AE addq.l #$2, a7 */
    push_long(m, r, 0x000547B6u);                                      /* 0x0547B0 jsr $5539e.l */
    r->pc = 0x0005539Eu;
    return 0;
L_0547B6:
    wr32(m, a5 - 0x7EB4u, rd32(m, a5 - 0x7EE4u));                      /* 0x0547B6 move.l -$7ee4(a5), -$7eb4(a5) */
    wr32(m, a5 - 0x7EBCu, rd32(m, a5 - 0x7EECu));                      /* 0x0547BC move.l -$7eec(a5), -$7ebc(a5) */
    push_word(m, r, 0x0004u);                                          /* 0x0547C2 move.w #$4, -(a7) */
    push_long(m, r, 0x000547CAu);                                      /* 0x0547C6 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0547CA:
    r->a[7] += 2u;                                                     /* 0x0547CA addq.l #$2, a7 */
    push_long(m, r, 0x000547D2u);                                      /* 0x0547CC jsr $5fd52.l */
    if (Kk_05FD52(m, r) < 0) return -1;
    push_long(m, r, 0x000547D8u);                                      /* 0x0547D2 jsr $55c0a.l */
    if (Kk_055C0A(m, r) < 0) return -1;
    push_word(m, r, 0x0002u);                                          /* 0x0547D8 move.w #$2, -(a7) */
    push_long(m, r, 0x000547E0u);                                      /* 0x0547DC jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0547E0:
    r->a[7] += 2u;                                                     /* 0x0547E0 addq.l #$2, a7 */
    push_long(m, r, 0x000547E8u);                                      /* 0x0547E2 jsr $56c00.l */
    if (Kk_056C00(m, r) < 0) return -1;
    wr32(m, a5 - 0x7EE4u, 0u);                                         /* 0x0547E8 clr.l -$7ee4(a5) */
    wr32(m, a5 - 0x7EECu, 0u);                                         /* 0x0547EC clr.l -$7eec(a5) */
    push_word(m, r, 0x0002u);                                          /* 0x0547F0 move.w #$2, -(a7) */
    push_long(m, r, 0x000547F8u);                                      /* 0x0547F4 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0547F8:
    r->a[7] += 2u;                                                     /* 0x0547F8 addq.l #$2, a7 */
    if (rd8(m, a5 - 0x7EF4u) == 0u) goto L_054818;                     /* 0x0547FA..0x0547FE tst.b -$7ef4(a5) ; beq.b $54818 */
L_054800:
    push_word(m, r, 0x0001u);                                          /* 0x054800 move.w #$1, -(a7) */
    push_long(m, r, 0x00054808u);                                      /* 0x054804 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_054808:
    r->a[7] += 2u;                                                     /* 0x054808 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6316u) & 0x20u) != 0u) goto L_05482A;           /* 0x05480A..0x054810 btst.b #$5, $6316(a5) ; bne.w $5482a */
    goto L_054800;                                                     /* 0x054814 bra.w $54800 */
L_054818:
    push_word(m, r, 0x0001u);                                          /* 0x054818 move.w #$1, -(a7) */
    push_long(m, r, 0x00054820u);                                      /* 0x05481C jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_054820:
    r->a[7] += 2u;                                                     /* 0x054820 addq.l #$2, a7 */
    if ((int16_t)r->d[0] >= 0) goto L_054818;                          /* 0x054822..0x054824 tst.w d0 ; bpl.b $54818 */
    { r->pc = 0x000544F4u; return 0; }                                 /* 0x054826 bra.w $544f4 */
L_05482A:
    wr8(m, a5 + 0x631Au, (uint8_t)(rd8(m, a5 + 0x631Au) | 0x4u));      /* 0x05482A bset.b #$2, $631a(a5) */
    push_word(m, r, 0x0001u);                                          /* 0x054830 move.w #$1, -(a7) */
    push_long(m, r, 0x00054838u);                                      /* 0x054834 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_054838:
    r->a[7] += 2u;                                                     /* 0x054838 addq.l #$2, a7 */
    push_word(m, r, 0x0007u);                                          /* 0x05483A move.w #$7, -(a7) */
    push_long(m, r, 0x00054842u);                                      /* 0x05483E jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x054842 addq.l #$2, a7 */
    push_long(m, r, 0x0004F57Cu);                                      /* 0x054844 move.l #$4f57c, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x05484A move.w #$3, -(a7) */
    push_long(m, r, 0x00054852u);                                      /* 0x05484E jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x054852 addq.l #$6, a7 */
    push_long(m, r, 0x00065E54u);                                      /* 0x054854 move.l #$65e54, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x05485A move.w #$3, -(a7) */
    push_long(m, r, 0x00054862u);                                      /* 0x05485E jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x054862 addq.l #$6, a7 */
    push_word(m, r, 0x01ECu);                                          /* 0x054864 move.w #$1ec, -(a7) */
    push_long(m, r, 0x0005486Eu);                                      /* 0x054868 jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x05486E addq.l #$2, a7 */
    wr16(m, a5 + 0x6364u, 0x0000u);                                    /* 0x054870 move.w #$0, $6364(a5) */
    push_word(m, r, 0x020Au);                                          /* 0x054876 move.w #$20a, -(a7) */
    push_long(m, r, 0x00054880u);                                      /* 0x05487A jsr $96ed4.l */
    r->pc = 0x00096ED4u;
    return 0;
L_054880:
    r->a[7] += 2u;                                                     /* 0x054880 addq.l #$2, a7 */
L_054882:
    push_word(m, r, 0x0001u);                                          /* 0x054882 move.w #$1, -(a7) */
    push_long(m, r, 0x0005488Au);                                      /* 0x054886 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05488A:
    r->a[7] += 2u;                                                     /* 0x05488A addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6317u) & 0x2u) != 0u) goto L_05489A;            /* 0x05488C..0x054892 btst.b #$1, $6317(a5) ; bne.w $5489a */
    goto L_054882;                                                     /* 0x054896 bra.w $54882 */
L_05489A:
    wr8(m, a5 + 0x6316u, (uint8_t)(rd8(m, a5 + 0x6316u) | 0x10u));     /* 0x05489A bset.b #$4, $6316(a5) */
    r->a[1] = a5 + 0x33CCu;                                            /* 0x0548A0 lea.l $33cc(a5), a1 */
    push_long(m, r, 0x000548A8u);                                      /* 0x0548A4 jsr $56a52(pc) */
    if (Kk_056A52(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x0548A8 move.w #$1, -(a7) */
    push_long(m, r, 0x000548B0u);                                      /* 0x0548AC jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0548B0:
    r->a[7] += 2u;                                                     /* 0x0548B0 addq.l #$2, a7 */
    push_long(m, r, 0x000548B8u);                                      /* 0x0548B2 jsr $24fe.l */
    if (sKk_0024FE(m, r) < 0) return -1;
    wr16(m, a5 - 0x7EB4u, 0x0000u);                                    /* 0x0548B8 move.w #$0, -$7eb4(a5) */
    wr16(m, a5 - 0x7EBCu, 0x0000u);                                    /* 0x0548BE move.w #$0, -$7ebc(a5) */
    push_word(m, r, 0x0001u);                                          /* 0x0548C4 move.w #$1, -(a7) */
    push_long(m, r, 0x000548CCu);                                      /* 0x0548C8 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0548CC:
    r->a[7] += 2u;                                                     /* 0x0548CC addq.l #$2, a7 */
    r->a[3] = a5 + 0x33CCu;                                            /* 0x0548CE lea.l $33cc(a5), a3 */
    r->d[0] = set_word(r->d[0], 0x0068u);                              /* 0x0548D2 move.w #$68, d0 */
    push_long(m, r, 0x000548DCu);                                      /* 0x0548D6 jsr $5edce.l */
    r->pc = 0x0005EDCEu;
    return 0;
L_0548DC:
    r->d[0] = 0x80000066u;                                             /* 0x0548DC move.l #$80000066, d0 */
    push_long(m, r, 0x000548E8u);                                      /* 0x0548E2 jsr $5edce.l */
    r->pc = 0x0005EDCEu;
    return 0;
L_0548E8:
    push_long(m, r, 0x000560F8u);                                      /* 0x0548E8 move.l #$560f8, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x0548EE move.w #$3, -(a7) */
    push_long(m, r, 0x000548F6u);                                      /* 0x0548F2 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x0548F6 addq.l #$6, a7 */
    push_word(m, r, 0x003Du);                                          /* 0x0548F8 move.w #$3d, -(a7) */
    push_long(m, r, 0x00054900u);                                      /* 0x0548FC jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x054900 addq.l #$2, a7 */
    push_word(m, r, 0x0010u);                                          /* 0x054902 move.w #$10, -(a7) */
    push_long(m, r, 0x0005490Au);                                      /* 0x054906 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05490A:
    r->a[7] += 2u;                                                     /* 0x05490A addq.l #$2, a7 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x00u;                         /* 0x05490C move.b #$0, d0 */
    push_long(m, r, r->d[0]);                                          /* 0x054910 move.l d0, -(a7) */
    push_word(m, r, 0x003Du);                                          /* 0x054912 move.w #$3d, -(a7) */
    push_long(m, r, 0x0005491Au);                                      /* 0x054916 jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x05491A addq.l #$6, a7 */
    { r->pc = 0x00054620u; return 0; }                                 /* 0x05491C bra.w $54620 */
}
