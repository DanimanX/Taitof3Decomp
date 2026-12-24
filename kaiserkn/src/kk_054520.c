/* ROM 0x054520: presentation of the final match, task body (goes on from 0x054514): 0x05452E starts it */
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


int Kk_054520(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x054620u: goto L_054620;
    case 0x00054520u: goto L_054520;
    case 0x00054528u: goto L_054528;
    case 0x0005452Eu: goto L_05452E;
    case 0x0005453Cu: goto L_05453C;
    case 0x00054572u: goto L_054572;
    case 0x0005458Eu: goto L_05458E;
    case 0x000545B4u: goto L_0545B4;
    case 0x000545D0u: goto L_0545D0;
    case 0x000545E0u: goto L_0545E0;
    case 0x000545ECu: goto L_0545EC;
    case 0x0005460Eu: goto L_05460E;
    case 0x0005463Eu: goto L_05463E;
    case 0x0005465Eu: goto L_05465E;
    case 0x0005467Eu: goto L_05467E;
    case 0x00054688u: goto L_054688;
    case 0x00054698u: goto L_054698;
    default: return -1;
    }

L_054520:
    push_word(m, r, 0x0001u);                                          /* 0x054520 move.w #$1, -(a7) */
    push_long(m, r, 0x00054528u);                                      /* 0x054524 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_054528:
    r->a[7] += 2u;                                                     /* 0x054528 addq.l #$2, a7 */
    { r->pc = 0x00054514u; return 0; }                                 /* 0x05452A bra.w $54514 */
L_05452E:
    wr8(m, a5 + 0x631Au, (uint8_t)(rd8(m, a5 + 0x631Au) | 0x4u));      /* 0x05452E bset.b #$2, $631a(a5) */
    push_word(m, r, 0x0001u);                                          /* 0x054534 move.w #$1, -(a7) */
    push_long(m, r, 0x0005453Cu);                                      /* 0x054538 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05453C:
    r->a[7] += 2u;                                                     /* 0x05453C addq.l #$2, a7 */
    push_word(m, r, 0x0006u);                                          /* 0x05453E move.w #$6, -(a7) */
    push_long(m, r, 0x00054546u);                                      /* 0x054542 jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x054546 addq.l #$2, a7 */
    push_long(m, r, 0x0004F57Cu);                                      /* 0x054548 move.l #$4f57c, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x05454E move.w #$3, -(a7) */
    push_long(m, r, 0x00054556u);                                      /* 0x054552 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x054556 addq.l #$6, a7 */
    push_long(m, r, 0x00065E54u);                                      /* 0x054558 move.l #$65e54, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x05455E move.w #$3, -(a7) */
    push_long(m, r, 0x00054566u);                                      /* 0x054562 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x054566 addq.l #$6, a7 */
    push_word(m, r, 0x020Au);                                          /* 0x054568 move.w #$20a, -(a7) */
    push_long(m, r, 0x00054572u);                                      /* 0x05456C jsr $96ed4.l */
    r->pc = 0x00096ED4u;
    return 0;
L_054572:
    r->a[7] += 2u;                                                     /* 0x054572 addq.l #$2, a7 */
    wr16(m, a5 + 0x6364u, 0x0000u);                                    /* 0x054574 move.w #$0, $6364(a5) */
    push_word(m, r, 0x01ECu);                                          /* 0x05457A move.w #$1ec, -(a7) */
    push_long(m, r, 0x00054584u);                                      /* 0x05457E jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x054584 addq.l #$2, a7 */
L_054586:
    push_word(m, r, 0x0001u);                                          /* 0x054586 move.w #$1, -(a7) */
    push_long(m, r, 0x0005458Eu);                                      /* 0x05458A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05458E:
    r->a[7] += 2u;                                                     /* 0x05458E addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6317u) & 0x2u) != 0u) goto L_05459E;            /* 0x054590..0x054596 btst.b #$1, $6317(a5) ; bne.w $5459e */
    goto L_054586;                                                     /* 0x05459A bra.w $54586 */
L_05459E:
    wr8(m, a5 + 0x6316u, (uint8_t)(rd8(m, a5 + 0x6316u) | 0x10u));     /* 0x05459E bset.b #$4, $6316(a5) */
    r->a[1] = a5 + 0x31CCu;                                            /* 0x0545A4 lea.l $31cc(a5), a1 */
    push_long(m, r, 0x000545ACu);                                      /* 0x0545A8 jsr $56a52(pc) */
    if (Kk_056A52(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x0545AC move.w #$1, -(a7) */
    push_long(m, r, 0x000545B4u);                                      /* 0x0545B0 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0545B4:
    r->a[7] += 2u;                                                     /* 0x0545B4 addq.l #$2, a7 */
    push_long(m, r, 0x000545BCu);                                      /* 0x0545B6 jsr $24fe.l */
    if (sKk_0024FE(m, r) < 0) return -1;
    wr16(m, a5 - 0x7EB4u, 0x0000u);                                    /* 0x0545BC move.w #$0, -$7eb4(a5) */
    wr16(m, a5 - 0x7EBCu, 0x0000u);                                    /* 0x0545C2 move.w #$0, -$7ebc(a5) */
    push_word(m, r, 0x0001u);                                          /* 0x0545C8 move.w #$1, -(a7) */
    push_long(m, r, 0x000545D0u);                                      /* 0x0545CC jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0545D0:
    r->a[7] += 2u;                                                     /* 0x0545D0 addq.l #$2, a7 */
    r->a[2] = a5 + 0x31CCu;                                            /* 0x0545D2 lea.l $31cc(a5), a2 */
    r->d[0] = set_word(r->d[0], 0x0067u);                              /* 0x0545D6 move.w #$67, d0 */
    push_long(m, r, 0x000545E0u);                                      /* 0x0545DA jsr $5edce.l */
    r->pc = 0x0005EDCEu;
    return 0;
L_0545E0:
    r->d[0] = 0x80000066u;                                             /* 0x0545E0 move.l #$80000066, d0 */
    push_long(m, r, 0x000545ECu);                                      /* 0x0545E6 jsr $5edce.l */
    r->pc = 0x0005EDCEu;
    return 0;
L_0545EC:
    push_long(m, r, 0x000560F8u);                                      /* 0x0545EC move.l #$560f8, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x0545F2 move.w #$3, -(a7) */
    push_long(m, r, 0x000545FAu);                                      /* 0x0545F6 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x0545FA addq.l #$6, a7 */
    push_word(m, r, 0x003Du);                                          /* 0x0545FC move.w #$3d, -(a7) */
    push_long(m, r, 0x00054604u);                                      /* 0x054600 jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x054604 addq.l #$2, a7 */
    push_word(m, r, 0x0010u);                                          /* 0x054606 move.w #$10, -(a7) */
    push_long(m, r, 0x0005460Eu);                                      /* 0x05460A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05460E:
    r->a[7] += 2u;                                                     /* 0x05460E addq.l #$2, a7 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFFu;                         /* 0x054610 move.b #$ff, d0 */
    push_long(m, r, r->d[0]);                                          /* 0x054614 move.l d0, -(a7) */
    push_word(m, r, 0x003Du);                                          /* 0x054616 move.w #$3d, -(a7) */
    push_long(m, r, 0x0005461Eu);                                      /* 0x05461A jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x05461E addq.l #$6, a7 */
L_054620:
    wr8(m, a5 + 0x631Cu, 0x00u);                                       /* 0x054620 move.b #$0, $631c(a5) */
    push_long(m, r, 0x0005627Au);                                      /* 0x054626 move.l #$5627a, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x05462C move.w #$3, -(a7) */
    push_long(m, r, 0x00054634u);                                      /* 0x054630 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x054634 addq.l #$6, a7 */
    push_word(m, r, 0x0014u);                                          /* 0x054636 move.w #$14, -(a7) */
    push_long(m, r, 0x0005463Eu);                                      /* 0x05463A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05463E:
    r->a[7] += 2u;                                                     /* 0x05463E addq.l #$2, a7 */
    wr8(m, a5 + 0x631Cu, 0x01u);                                       /* 0x054640 move.b #$1, $631c(a5) */
    push_long(m, r, 0x0005627Au);                                      /* 0x054646 move.l #$5627a, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x05464C move.w #$3, -(a7) */
    push_long(m, r, 0x00054654u);                                      /* 0x054650 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x054654 addq.l #$6, a7 */
    push_word(m, r, 0x0014u);                                          /* 0x054656 move.w #$14, -(a7) */
    push_long(m, r, 0x0005465Eu);                                      /* 0x05465A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05465E:
    r->a[7] += 2u;                                                     /* 0x05465E addq.l #$2, a7 */
    wr8(m, a5 + 0x631Cu, 0x02u);                                       /* 0x054660 move.b #$2, $631c(a5) */
    push_long(m, r, 0x0005627Au);                                      /* 0x054666 move.l #$5627a, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x05466C move.w #$3, -(a7) */
    push_long(m, r, 0x00054674u);                                      /* 0x054670 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x054674 addq.l #$6, a7 */
    push_word(m, r, 0x0014u);                                          /* 0x054676 move.w #$14, -(a7) */
    push_long(m, r, 0x0005467Eu);                                      /* 0x05467A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05467E:
    r->a[7] += 2u;                                                     /* 0x05467E addq.l #$2, a7 */
    push_word(m, r, 0x0078u);                                          /* 0x054680 move.w #$78, -(a7) */
    push_long(m, r, 0x00054688u);                                      /* 0x054684 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_054688:
    r->a[7] += 2u;                                                     /* 0x054688 addq.l #$2, a7 */
    wr8(m, a5 + 0x6316u, (uint8_t)(rd8(m, a5 + 0x6316u) | 0x80u));     /* 0x05468A bset.b #$7, $6316(a5) */
L_054690:
    push_word(m, r, 0x0001u);                                          /* 0x054690 move.w #$1, -(a7) */
    push_long(m, r, 0x00054698u);                                      /* 0x054694 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_054698:
    r->a[7] += 2u;                                                     /* 0x054698 addq.l #$2, a7 */
    goto L_054690;                                                     /* 0x05469A bra.w $54690 */
}
