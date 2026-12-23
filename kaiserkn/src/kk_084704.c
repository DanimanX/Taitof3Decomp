/* ROM 0x084704, 0x085014, 0x085168, 0x0851FA, 0x08534E, 0x085A7E: first call of the objects of the scene table at 0x084494: they set
 * the size -4(A2) and the next handler -0xC(A2). 0x084A00: draws the text 0x084AA4. 0x085030, 0x08518A, 0x085216, 0x085380,
 * 0x0853A2: the handlers for the next frames; 0x08541A: frame counter, then the drawing routine at A2+0xE.
 * Every jsr ends the run: return address pushed, r->pc = callee; the
 * code goes on at that return address. */
#include "kk_auto.h"

int Kk_084704(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];
    int zero;

    switch (r->pc) {
    case 0x084A00u: goto L_084A00;
    case 0x085014u: goto L_085014;
    case 0x085030u: goto L_085030;
    case 0x085168u: goto L_085168;
    case 0x08518Au: goto L_08518A;
    case 0x0851FAu: goto L_0851FA;
    case 0x085216u: goto L_085216;
    case 0x08534Eu: goto L_08534E;
    case 0x085380u: goto L_085380;
    case 0x0853A2u: goto L_0853A2;
    case 0x08541Au: goto L_08541A;
    case 0x08542Au: goto L_08542A;
    case 0x085A7Eu: goto L_085A7E;
    case 0x084728u: goto L_084728;
    case 0x085386u: goto L_085386;
    default: goto L_084704;
    }
L_084704:
    wr16(m, a2 - 0x04u, 0x0298u);                                      /* 0x084704 move.w #$298, -$4(a2) */
    wr8(m, r->a[5] + 0x75E6u, 0x00u);                                  /* 0x08470A move.b #$0, $75e6(a5) */
    wr8(m, r->a[5] + 0x75E7u, 0x00u);                                  /* 0x084710 move.b #$0, $75e7(a5) */
    wr8(m, r->a[5] + 0x75E8u, 0x00u);                                  /* 0x084716 move.b #$0, $75e8(a5) */
    if (rd8(m, r->a[5] + 0x45B5u) != 0xFFu) { r->pc = 0x084732u; return 0; } /* 0x08471C cmpi.b #$ff, $45b5(a5) ; 0x084722 bne.b $84732 */
    push_long(m, r, 0x084728u);                                        /* 0x084724 jsr $84a00(pc) */
    r->pc = 0x084A00u;
    return 0;
L_084728:
    wr8(m, r->a[5] + 0x75E7u, 0xFFu);                                  /* 0x084728 move.b #$ff, $75e7(a5) */
    r->pc = 0x08488Eu; return 0;                                       /* 0x08472E bra.w $8488e */
L_084A00:
    r->d[0] = 0xE20001Fu;                                              /* 0x084A00 move.l #$e20001f, d0 */
    r->a[0] = 0x084AA4u;                                               /* 0x084A06 lea.l $84aa4.l, a0 */
    r->pc = 0x084A0Cu;
    return 0;
L_085014:
    wr16(m, a2 - 0x04u, 0x0008u);                                      /* 0x085014 move.w #$8, -$4(a2) */
    wr32(m, a2 - 0x0Cu, 0x85030u);                                     /* 0x08501A move.l #$85030, -$c(a2) */
    wr32(m, a2, 0x1800000u);                                           /* 0x085022 move.l #$1800000, (a2) */
    wr32(m, a2 + 0x04u, 0xB80000u);                                    /* 0x085028 move.l #$b80000, $4(a2) */
L_085030:
    r->d[0] = 0x1880000u;                                              /* 0x085030 move.l #$1880000, d0 */
    r->d[0] -= rd32(m, a2);                                            /* 0x085036 sub.l (a2), d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);                       /* 0x085038 asr.l #$8, d0 */
    wr32(m, a2, (uint32_t)(rd32(m, a2) + r->d[0]));                    /* 0x08503A add.l d0, (a2) */
    r->d[0] = 0xD00000u;                                               /* 0x08503C move.l #$d00000, d0 */
    r->d[0] -= rd32(m, a2 + 0x04u);                                    /* 0x085042 sub.l $4(a2), d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);                       /* 0x085046 asr.l #$8, d0 */
    wr32(m, a2 + 0x04u, (uint32_t)(rd32(m, a2 + 0x04u) + r->d[0]));    /* 0x085048 add.l d0, $4(a2) */
    r->d[0] = set_word(r->d[0], 0x1086u);                              /* 0x08504C move.w #$1086, d0 */
    r->d[2] = set_word(r->d[2], rd16(m, a2));                          /* 0x085050 move.w (a2), d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - rd16(m, r->a[5] - 0x7EB4u))); /* 0x085052 sub.w -$7eb4(a5), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, a2 + 0x04u));                  /* 0x085056 move.w $4(a2), d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - rd16(m, r->a[5] - 0x7EBCu))); /* 0x08505A sub.w -$7ebc(a5), d3 */
    r->pc = 0x08505Eu;
    return 0;
L_085168:
    wr16(m, a2 - 0x04u, 0x000Au);                                      /* 0x085168 move.w #$a, -$4(a2) */
    wr32(m, a2 - 0x0Cu, 0x8518Au);                                     /* 0x08516E move.l #$8518a, -$c(a2) */
    wr32(m, a2, 0x200000u);                                            /* 0x085176 move.l #$200000, (a2) */
    wr32(m, a2 + 0x04u, 0x1000u);                                      /* 0x08517C move.l #$1000, $4(a2) */
    wr16(m, a2 + 0x08u, 0x0000u);                                      /* 0x085184 move.w #$0, $8(a2) */
L_08518A:
    if ((rd8(m, r->a[5] + 0x13A9u) & 0x01u) != 0u) goto L_0851C8;      /* 0x08518A btst.b #$0, $13a9(a5) ; 0x085190 bne.b $851c8 */
    r->d[0] = rd32(m, a2 + 0x04u);                                     /* 0x085192 move.l $4(a2), d0 */
    if ((int16_t)rd16(m, a2 + 0x08u) < 0) goto L_0851A6;               /* 0x085196 tst.w $8(a2) ; 0x08519A bmi.b $851a6 */
    wr32(m, a2, (uint32_t)(rd32(m, a2) + r->d[0]));                    /* 0x08519C add.l d0, (a2) */
    if ((int16_t)rd16(m, a2) >= 0x220) goto L_0851B4;                  /* 0x08519E cmpi.w #$220, (a2) ; 0x0851A2 bge.b $851b4 */
    goto L_0851AE;                                                     /* 0x0851A4 bra.b $851ae */
L_0851A6:
    wr32(m, a2, (uint32_t)(rd32(m, a2) - r->d[0]));                    /* 0x0851A6 sub.l d0, (a2) */
    if ((int16_t)rd16(m, a2) <= 0x60) goto L_0851B4;                   /* 0x0851A8 cmpi.w #$60, (a2) ; 0x0851AC ble.b $851b4 */
L_0851AE:
    r->d[0] -= 0x1000u;                                                /* 0x0851AE subi.l #$1000, d0 */
L_0851B4:
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);                       /* 0x0851B4 asr.l #$6, d0 */
    wr32(m, a2 + 0x04u, (uint32_t)(rd32(m, a2 + 0x04u) - r->d[0]));    /* 0x0851B6 sub.l d0, $4(a2) */
    if (rd32(m, a2 + 0x04u) >= 0x40u) goto L_0851C8;                   /* 0x0851BA cmpi.l #$40, $4(a2) ; 0x0851C2 bcc.b $851c8 */
    wr16(m, a2 + 0x08u, (uint16_t)~rd16(m, a2 + 0x08u));               /* 0x0851C4 not.w $8(a2) */
L_0851C8:
    r->d[2] = set_word(r->d[2], rd16(m, a2));                          /* 0x0851C8 move.w (a2), d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - rd16(m, r->a[5] - 0x7ED4u))); /* 0x0851CA sub.w -$7ed4(a5), d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);                    /* 0x0851CE move.w d2, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0038u)); /* 0x0851D0 addi.w #$38, d0 */
    if ((uint16_t)r->d[0] < 0x01B0u) goto L_0851DC;                    /* 0x0851D4 cmpi.w #$1b0, d0 ; 0x0851D8 bcs.b $851dc */
    r->pc = rd32(m, r->a[7]);                                          /* 0x0851DA rts */
    r->a[7] += 4u;
    return 0;
L_0851DC:
    r->d[0] = set_word(r->d[0], 0x1079u);                              /* 0x0851DC move.w #$1079, d0 */
    r->d[3] = set_word(r->d[3], 0x00C0u);                              /* 0x0851E0 move.w #$c0, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - rd16(m, r->a[5] - 0x7EDCu))); /* 0x0851E4 sub.w -$7edc(a5), d3 */
    r->pc = 0x0851E8u;
    return 0;
L_0851FA:
    wr16(m, a2 - 0x04u, 0x000Cu);                                      /* 0x0851FA move.w #$c, -$4(a2) */
    if (rd8(m, r->a[5] + 0x45B5u) == 0xFFu) { r->pc = 0x08521Eu; return 0; } /* 0x085200 cmpi.b #$ff, $45b5(a5) ; 0x085206 beq.b $8521e */
    wr32(m, a2 - 0x0Cu, 0x85216u);                                     /* 0x085208 move.l #$85216, -$c(a2) */
    wr16(m, a2 + 0x08u, 0x0096u);                                      /* 0x085210 move.w #$96, $8(a2) */
L_085216:
    wr16(m, a2 + 0x08u, (uint16_t)(rd16(m, a2 + 0x08u) - 0x0001u));    /* 0x085216 subq.w #$1, $8(a2) */
    if (rd16(m, a2 + 0x08u) == 0u) { r->pc = 0x08521Eu; return 0; }    /* 0x08521A beq.b $8521e */
    r->pc = rd32(m, r->a[7]);                                          /* 0x08521C rts */
    r->a[7] += 4u;
    return 0;
L_08534E:
    wr16(m, a2 - 0x04u, 0x0012u);                                      /* 0x08534E move.w #$12, -$4(a2) */
    wr32(m, a2 - 0x0Cu, 0x85380u);                                     /* 0x085354 move.l #$85380, -$c(a2) */
    wr16(m, a2, 0x0002u);                                              /* 0x08535C move.w #$2, (a2) */
    wr16(m, a2 + 0x0Cu, 0xFFFFu);                                      /* 0x085360 move.w #$ffff, $c(a2) */
    if (rd8(m, r->a[5] + 0x45B5u) != 0xFFu) goto L_085378;             /* 0x085366 cmpi.b #$ff, $45b5(a5) ; 0x08536C bne.b $85378 */
    wr32(m, a2 + 0x0Eu, 0x8544Eu);                                     /* 0x08536E move.l #$8544e, $e(a2) */
    goto L_085380;                                                     /* 0x085376 bra.b $85380 */
L_085378:
    wr32(m, a2 + 0x0Eu, 0x8542Au);                                     /* 0x085378 move.l #$8542a, $e(a2) */
L_085380:
    push_long(m, r, 0x085386u);                                        /* 0x085380 jsr $8541a.l */
    r->pc = 0x08541Au;
    return 0;
L_085386:
    if (rd8(m, r->a[5] + 0x5EA2u) != 0u) goto L_08538E;                /* 0x085386 tst.b $5ea2(a5) ; 0x08538A bne.b $8538e */
    r->pc = rd32(m, r->a[7]);                                          /* 0x08538C rts */
    r->a[7] += 4u;
    return 0;
L_08538E:
    wr16(m, a2, (uint16_t)(rd16(m, a2) - 0x0001u));                    /* 0x08538E subq.w #$1, (a2) */
    if (rd16(m, a2) == 0u) goto L_085394;                              /* 0x085390 beq.b $85394 */
    r->pc = rd32(m, r->a[7]);                                          /* 0x085392 rts */
    r->a[7] += 4u;
    return 0;
L_085394:
    wr32(m, a2 - 0x0Cu, 0x853A2u);                                     /* 0x085394 move.l #$853a2, -$c(a2) */
    wr16(m, a2 + 0x0Cu, 0x003Bu);                                      /* 0x08539C move.w #$3b, $c(a2) */
L_0853A2:
    if ((rd8(m, r->a[5] + 0x13A9u) & 0x01u) != 0u) { r->pc = 0x085418u; return 0; } /* 0x0853A2 btst.b #$0, $13a9(a5) ; 0x0853A8 bne.b $85418 */
    r->d[4] = 0xFFFEu;                                                 /* 0x0853AA move.l #$fffe, d4 */
    zero = (rd8(m, a2) & 0x01u) == 0u;                                 /* 0x0853B0 bchg.b #$0, (a2) */
    wr8(m, a2, rd8(m, a2) ^ 0x01u);
    if (zero) goto L_0853D8;                                           /* 0x0853B4 beq.b $853d8 */
    r->a[4] = 0x085944u;                                               /* 0x0853B6 lea.l $85944.l, a4 */
    r->d[7] = 0x1u;                                                    /* 0x0853BC moveq #$1, d7 */
    r->a[3] = a2 + 0x02u;                                              /* 0x0853BE lea.l $2(a2), a3 */
    r->d[0] = rd32(m, r->a[5] + 0x5E9Au);                              /* 0x0853C2 move.l $5e9a(a5), d0 */
    wr32(m, a2 + 0x02u, (uint32_t)(rd32(m, a2 + 0x02u) + r->d[0]));    /* 0x0853C6 add.l d0, $2(a2) */
    wr32(m, a2 + 0x04u, (uint32_t)(rd32(m, a2 + 0x04u) + r->d[0]));    /* 0x0853CA add.l d0, $4(a2) */
    wr32(m, a2 + 0x02u, (uint32_t)(rd32(m, a2 + 0x02u) & 0x30003u));   /* 0x0853CE andi.l #$30003, $2(a2) */
    r->pc = 0x0853FAu; return 0;                                       /* 0x0853D6 bra.b $853fa */
L_0853D8:
    r->a[4] = 0x085954u;                                               /* 0x0853D8 lea.l $85954.l, a4 */
    r->d[7] = 0x2u;                                                    /* 0x0853DE moveq #$2, d7 */
    r->a[3] = a2 + 0x06u;                                              /* 0x0853E0 lea.l $6(a2), a3 */
    r->d[0] = rd32(m, r->a[5] + 0x5E9Au);                              /* 0x0853E4 move.l $5e9a(a5), d0 */
    wr32(m, a2 + 0x08u, (uint32_t)(rd32(m, a2 + 0x08u) + r->d[0]));    /* 0x0853E8 add.l d0, $8(a2) */
    wr16(m, a2 + 0x06u, (uint16_t)(rd16(m, a2 + 0x06u) & 0x0003u));    /* 0x0853EC andi.w #$3, $6(a2) */
    wr32(m, a2 + 0x08u, (uint32_t)(rd32(m, a2 + 0x08u) & 0x30003u));   /* 0x0853F2 andi.l #$30003, $8(a2) */
    r->pc = 0x0853FAu;
    return 0;
L_08541A:
    if (rd8(m, r->a[5] + 0x5796u) != 0u) goto L_085424;                /* 0x08541A tst.b $5796(a5) ; 0x08541E bne.b $85424 */
    wr16(m, a2 + 0x0Cu, (uint16_t)(rd16(m, a2 + 0x0Cu) + 0x0001u));    /* 0x085420 addq.w #$1, $c(a2) */
L_085424:
    r->pc = rd32(m, a2 + 0x0Eu);                                       /* 0x085424 jmp ([$e, a2]) */
    return 0;
L_08542A:
    if (rd16(m, a2 + 0x0Cu) < 0x0300u) goto L_08543A;                  /* 0x08542A cmpi.w #$300, $c(a2) ; 0x085430 bcs.b $8543a */
    wr32(m, a2 + 0x0Eu, 0x8544Eu);                                     /* 0x085432 move.l #$8544e, $e(a2) */
L_08543A:
    r->a[4] = 0x0855B4u;                                               /* 0x08543A lea.l $855b4.l, a4 */
    r->d[7] = set_word(r->d[7], 0x001Bu);                              /* 0x085440 move.w #$1b, d7 */
    r->d[0] = set_word(r->d[0], 0x130Au);                              /* 0x085444 move.w #$130a, d0 */
    r->d[6] = set_word(r->d[6], 0xFFFDu);                              /* 0x085448 move.w #$fffd, d6 */
    r->pc = 0x085470u; return 0;                                       /* 0x08544C bra.b $85470 */
L_085A7E:
    wr16(m, a2 - 0x04u, 0x0182u);                                      /* 0x085A7E move.w #$182, -$4(a2) */
    if (rd8(m, r->a[5] + 0x45B5u) != 0xFFu) goto L_085A96;             /* 0x085A84 cmpi.b #$ff, $45b5(a5) ; 0x085A8A bne.b $85a96 */
    wr32(m, a2 - 0x0Cu, 0x85B3Au);                                     /* 0x085A8C move.l #$85b3a, -$c(a2) */
    r->pc = rd32(m, r->a[7]);                                          /* 0x085A94 rts */
    r->a[7] += 4u;
    return 0;
L_085A96:
    wr32(m, a2 - 0x0Cu, 0x85AD8u);                                     /* 0x085A96 move.l #$85ad8, -$c(a2) */
    wr16(m, a2, 0x00E0u);                                              /* 0x085A9E move.w #$e0, (a2) */
    r->d[0] = set_word(r->d[0], 0x3800u);                              /* 0x085AA2 move.w #$3800, d0 */
    r->pc = 0x085AA6u;
    return 0;
}
