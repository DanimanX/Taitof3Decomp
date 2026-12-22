/* ROM 0x0117FC: Fighter throw/grab sequence controller (animates thrown opponent and yields via 0x0066DE). */
#include "kk_auto.h"

/* movem.l d0,-(a7) ; move.w #sound,d0 ; jsr $7c16.l ; movem.l (a7)+,d0 */
static int play_sound(const f3mem_t *m, f3regs_t *r, uint16_t sound, uint32_t ret)
{
    push_long(m, r, r->d[0]);
    r->d[0] = set_word(r->d[0], sound);
    push_long(m, r, ret);
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

/* 0x007C68: add D0.w to the opponent's damage counter at A3+0xEA */
static int add_damage(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[3] + 0xEAu;

    wr16(m, addr, (uint16_t)(rd16(m, addr) + (uint16_t)r->d[0]));      /* 0x007C68 add.w d0, $ea(a3) */
    r->a[7] += 4u;                                                     /* 0x007C6C rts */
    return 0;
}

/* 0x000C34: replace a task: remove those with the ID at 4(SP), then start it again (falls into 0x000C3E) */
static int restart_task(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, rd16(m, r->a[7] + 4u));                            /* 0x000C34 move.w $4(a7), -(a7) */
    push_long(m, r, 0x000C3Cu);                                        /* 0x000C38 jsr $b56(pc) */
    if (Kk_000B56(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x000C3C addq.l #$2, a7 */
    return Kk_000C3E(m, r);
}

int Kk_0117FC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01193Au: goto L_01193A;
    case 0x011A34u: goto L_011A34;
    default: goto L_0117FC;
    }
L_0117FC:
    wr16(m, a2 + 0x5Au, 0x005Bu);                                      /* 0x0117FC move.w #$5b, $5a(a2) */
    push_long(m, r, 0x011806u);                                        /* 0x011802 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    push_long(m, r, r->d[0]);                                          /* 0x011806 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x14u));             /* 0x01180A move.w $14(a3), d0 */
    push_long(m, r, 0x011814u);                                        /* 0x01180E jsr $7c2e.l */
    if (Kk_007C2E(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x011814 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    if (play_sound(m, r, 0xB2u, 0x011826u) < 0) return -1;             /* 0x011818..0x011826 jsr $7c16.l, sound 0xB2 */
    wr8(m, r->a[3], (uint8_t)(rd8(m, r->a[3]) | 0x04u));               /* 0x01182A bset.b #$2, $0(a3) */
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) | 0x04u));         /* 0x011830 bset.b #$2, $2(a2) */
    wr32(m, r->a[3] + 0x04u, rd32(m, a2 + 0x04u));                     /* 0x011836 move.l $4(a2), $4(a3) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01183C clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x011840 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x011844 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x011848 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01184C clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x011850 move.w #$b, $10(a2) */
    wr16(m, r->a[3] + 0x10u, 0x0009u);                                 /* 0x011856 move.w #$9, $10(a3) */
    wr16(m, r->a[3] + 0x0Cu, rd16(m, a2 + 0x0Cu));                     /* 0x01185C move.w $c(a2), $c(a3) */
    wr16(m, r->a[3] + 0x1Au, 0x0022u);                                 /* 0x011862 move.w #$22, $1a(a3) */
    wr16(m, a2 + 0x1Eu, 0u);                                           /* 0x011868 clr.w $1e(a2) */
    r->d[7] = 0x0u;                                                    /* 0x01186C moveq #$0, d7 */
    wr8(m, r->a[5] + 0x6174u, 0xFFu);                                  /* 0x01186E st.b $6174(a5) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_011884;             /* 0x011872..0x011878 btst.b #$0, $c(a2) ; beq.b $11884 */
    wr32(m, r->a[3] + 0x04u, (uint32_t)(rd32(m, r->a[3] + 0x04u) + 0xFFE40000u)); /* 0x01187A..0x011882 addi.l #$ffe40000, $4(a3) ; bra.b $1188c */
    goto L_01188C;
L_011884:
    wr32(m, r->a[3] + 0x04u, (uint32_t)(rd32(m, r->a[3] + 0x04u) + 0x1C0000u)); /* 0x011884 addi.l #$1c0000, $4(a3) */
L_01188C:
    wr32(m, a2 + 0x04u, rd32(m, r->a[3] + 0x04u));                     /* 0x01188C move.l $4(a3), $4(a2) */
L_011892:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x011892 move.w $0(a4), d0 */
    if ((uint16_t)r->d[0] != rd16(m, a2 + 0x62u)) goto L_0118CE;       /* 0x011896..0x01189A cmp.w $62(a2), d0 ; bne.b $118ce */
    r->a[1] += 0x0Eu;                                                  /* 0x01189C lea.l $e(a1), a1 */
    if ((int16_t)rd16(m, r->a[1]) < 0) goto L_011942;                  /* 0x0118A0..0x0118A2 tst.w (a1) ; bmi.w $11942 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x0Cu));             /* 0x0118A6 move.w $c(a1), d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_0118B4;             /* 0x0118AA..0x0118B0 btst.b #$0, $c(a2) ; bne.b $118b4 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x0118B2 neg.w d0 */
L_0118B4:
    wr16(m, a2 + 0x04u, (uint16_t)(rd16(m, a2 + 0x04u) + (uint16_t)r->d[0])); /* 0x0118B4 add.w d0, $4(a2) */
    r->d[1] = 0x120000u;                                               /* 0x0118B8 move.l #$120000, d1 */
    push_long(m, r, 0x0118C2u);                                        /* 0x0118BE jsr $7a12.w */
    if (Kk_007A12(m, r) < 0) return -1;
    if ((r->sr & 0x0004u) != 0u) goto L_0118C8;                        /* 0x0118C2 beq.b $118c8 */
    wr32(m, a2 + 0x04u, (uint32_t)(rd32(m, a2 + 0x04u) + r->d[2]));    /* 0x0118C4 add.l d2, $4(a2) */
L_0118C8:
    wr16(m, a2 + 0x08u, rd16(m, r->a[1] + 0x06u));                     /* 0x0118C8 move.w $6(a1), $8(a2) */
L_0118CE:
    wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x08u));                     /* 0x0118CE move.w $8(a1), $1c(a2) */
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x0118D4 movea.l $aa(a2), a0 */
    push_long(m, r, 0x0118DCu);                                        /* 0x0118D8 jsr $11a52(pc) */
    if (Kk_011A52(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x04u));                  /* 0x0118DC move.w $4(a2), d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_0118EE;             /* 0x0118E0..0x0118E6 btst.b #$0, $c(a2) ; bne.b $118ee */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[1] + 0x04u))); /* 0x0118E8..0x0118EC add.w $4(a1), d0 ; bra.b $118f2 */
    goto L_0118F2;
L_0118EE:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, r->a[1] + 0x04u))); /* 0x0118EE sub.w $4(a1), d0 */
L_0118F2:
    wr16(m, r->a[3] + 0x04u, (uint16_t)r->d[0]);                       /* 0x0118F2 move.w d0, $4(a3) */
    if (rd8(m, r->a[5] + 0x3C24u) != 0u) goto L_011932;                /* 0x0118F6..0x0118FA tst.b $3c24(a5) ; bne.b $11932 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1]));                     /* 0x0118FC move.w (a1), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[3] + 0x16u))); /* 0x0118FE add.w $16(a3), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x011902 move.w d0, (a0)+ */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x04u));             /* 0x011904 move.w $4(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x04u))); /* 0x011908 sub.w $4(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x01190C move.w d0, (a0)+ */
    wr16(m, a2 + 0xAEu, rd16(m, r->a[3] + 0x04u));                     /* 0x01190E move.w $4(a3), $ae(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x08u));             /* 0x011914 move.w $8(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x08u))); /* 0x011918 sub.w $8(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x01191C move.w d0, (a0)+ */
    wr16(m, r->a[0], rd16(m, r->a[3] + 0x10u)); r->a[0] += 2u;         /* 0x01191E move.w $10(a3), (a0)+ */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[3] + 0x12u));             /* 0x011922 move.w $12(a3), d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] | rd16(m, a2 + 0x0Cu))); /* 0x011926 or.w $c(a2), d5 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[1] + 0x02u));             /* 0x01192A move.w $2(a1), d1 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] ^ (uint16_t)r->d[1])); /* 0x01192E eor.w d1, d5 */
    wr16(m, r->a[0], (uint16_t)r->d[5]);                               /* 0x011930 move.w d5, (a0) */
L_011932:
    push_long(m, r, r->a[3]);                                          /* 0x011932 movem.l d6/a1/a3, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x01193Au);                                        /* 0x011936 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01193A:
    r->d[6] = rd32(m, r->a[7]);                                        /* 0x01193A movem.l (a7)+, d6/a1/a3 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    goto L_011892;                                                     /* 0x01193E bra.w $11892 */
L_011942:
    if (play_sound(m, r, 0x39u, 0x011950u) < 0) return -1;             /* 0x011942..0x011950 jsr $7c16.l, sound 0x39 */
    if (play_sound(m, r, 0xB2u, 0x011962u) < 0) return -1;             /* 0x011954..0x011962 jsr $7c16.l, sound 0xB2 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x02u));             /* 0x011966 move.w $2(a1), d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_011974;             /* 0x01196A..0x011970 btst.b #$0, $c(a2) ; bne.b $11974 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x011972 neg.w d0 */
L_011974:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[3] + 0x04u))); /* 0x011974 add.w $4(a3), d0 */
    wr16(m, a2 + 0x04u, (uint16_t)r->d[0]);                            /* 0x011978 move.w d0, $4(a2) */
    r->a[1] += 0x04u;                                                  /* 0x01197C lea.l $4(a1), a1 */
    wr32(m, a2 + 0x08u, 0u);                                           /* 0x011980..0x011984 clr.l $8(a2) ; bra.w $11a1e */
    goto L_011A1E;
L_011988:
    if (rd16(m, a2 + 0x5Eu) == 0u) goto L_0119A0;                      /* 0x011988..0x01198C tst.w $5e(a2) ; beq.b $119a0 */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFEu));         /* 0x01198E bclr.b #$0, $3(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x011994 clr.w $5e(a2) */
    push_long(m, r, 0x01199Cu);                                        /* 0x011998 jsr $76f6.w */
    if (Kk_0076F6(m, r) < 0) return -1;
    r->pc = 0x0103D4u; return 0;                                       /* 0x01199C bra.w $103d4 */
L_0119A0:
    if ((uint16_t)r->d[7] != 0u) goto L_011A2C;                        /* 0x0119A0..0x0119A2 tst.w d7 ; bne.w $11a2c */
    if (rd8(m, r->a[4] + 0x06u) != 0x01u) goto L_011A10;               /* 0x0119A6..0x0119AC cmpi.b #$1, $6(a4) ; bne.b $11a10 */
    r->a[0] = r->a[4];                                                 /* 0x0119AE movea.l a4, a0 */
    push_long(m, r, r->a[1]);                                          /* 0x0119B0 movem.l a1, -(a7) */
    r->a[1] = rd32(m, a2 + 0x6Cu);                                     /* 0x0119B4 movea.l $6c(a2), a1 */
    push_long(m, r, 0x0119BEu);                                        /* 0x0119B8 jsr $3cf3e.l */
    if (Kk_03CF3E(m, r) < 0) return -1;
    a2 = r->a[2]; /* the callee leaves A2 = +0x6C of the victim (normally this fighter) */
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x0119BE movem.l (a7)+, a1 */
    r->a[7] += 4u;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x04u));             /* 0x0119C2 move.w $4(a1), d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_0119D0;             /* 0x0119C6..0x0119CC btst.b #$0, $c(a2) ; bne.b $119d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x0119CE neg.w d0 */
L_0119D0:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x04u))); /* 0x0119D0 add.w $4(a2), d0 */
    wr16(m, r->a[3] + 0x04u, (uint16_t)r->d[0]);                       /* 0x0119D4 move.w d0, $4(a3) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x08u));             /* 0x0119D8 move.w $8(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[1] + 0x06u))); /* 0x0119DC add.w $6(a1), d0 */
    wr16(m, r->a[3] + 0x08u, (uint16_t)r->d[0]);                       /* 0x0119E0 move.w d0, $8(a3) */
    r->d[0] = set_word(r->d[0], 0x0032u);                              /* 0x0119E4 move.w #$32, d0 */
    push_long(m, r, 0x0119ECu);                                        /* 0x0119E8 jsr $7c68.w */
    if (add_damage(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x003Cu);                              /* 0x0119EC move.w #$3c, d0 */
    push_long(m, r, 0x0119F4u);                                        /* 0x0119F0 jsr $7c6e.w */
    if (Kk_007C6E(m, r) < 0) return -1;
    push_long(m, r, r->a[3]);                                          /* 0x0119F4 move.l a3, -(a7) */
    push_word(m, r, rd16(m, r->a[3] + 0x14u));                         /* 0x0119F6 move.w $14(a3), -(a7) */
    push_long(m, r, 0x0119FEu);                                        /* 0x0119FA jsr $c34.w */
    if (restart_task(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x0119FE addq.l #$6, a7 */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x011A00 move.w $20(a2), $1e(a2) */
    r->d[7] = 0xFFFFFFFFu;                                             /* 0x011A06 moveq #$ff, d7 */
    wr8(m, r->a[5] + 0x3C25u, 0xFFu);                                  /* 0x011A08 st.b $3c25(a5) */
    wr8(m, r->a[5] + 0x6174u, 0u);                                     /* 0x011A0C sf.b $6174(a5) */
L_011A10:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x011A10 move.w $0(a4), d0 */
    if ((uint16_t)r->d[0] != rd16(m, a2 + 0x62u)) goto L_011A1E;       /* 0x011A14..0x011A18 cmp.w $62(a2), d0 ; bne.b $11a1e */
    r->a[1] += 0x0Cu;                                                  /* 0x011A1A lea.l $c(a1), a1 */
L_011A1E:
    wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x08u));                     /* 0x011A1E move.w $8(a1), $1c(a2) */
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x011A24 movea.l $aa(a2), a0 */
    push_long(m, r, 0x011A2Cu);                                        /* 0x011A28 jsr $75f8.w */
    if (Kk_0075F8(m, r) < 0) return -1;
L_011A2C:
    push_long(m, r, r->a[3]);                                          /* 0x011A2C movem.l d6/a1/a3, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x011A34u);                                        /* 0x011A30 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_011A34:
    r->d[6] = rd32(m, r->a[7]);                                        /* 0x011A34 movem.l (a7)+, d6/a1/a3 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_011988;                   /* 0x011A38..0x011A3C cmpi.w #$ffff, d7 ; bne.w $11988 */
    r->d[7] = 0xFFFFFFFEu;                                             /* 0x011A40 moveq #$fe, d7 */
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) & 0xFBu));         /* 0x011A42 bclr.b #$2, $2(a2) */
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                          /* 0x011A48..0x011A4E move.w $bc(a2), $1c(a2) ; bra.w $11988 */
    goto L_011988;
}
