/* ROM 0x018000: play the paired attack animation and transfer to the landing state. */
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

int Kk_018000(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x0181ACu: goto L_0181AC;
    case 0x018208u: goto L_018208;
    default: goto L_018000;
    }
L_018000:
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x018000 bclr.b #$2, $3(a2) */
    wr32(m, r->a[3] + 0x04u, rd32(m, a2 + 0x04u));                     /* 0x018006 move.l $4(a2), $4(a3) */
    wr32(m, a2 + 0x08u, (uint32_t)(rd32(m, a2 + 0x08u) + 0x20000u));   /* 0x01800C addi.l #$20000, $8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x018014 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x018018 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01801C clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x018020 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x018024 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x018028 move.w #$b, $10(a2) */
    wr16(m, r->a[3] + 0x10u, 0x000Au);                                 /* 0x01802E move.w #$a, $10(a3) */
    wr16(m, a2 + 0x1Eu, 0u);                                           /* 0x018034 clr.w $1e(a2) */
    wr16(m, r->a[3] + 0x0Cu, rd16(m, a2 + 0x0Cu));                     /* 0x018038 move.w $c(a2), $c(a3) */
    wr16(m, r->a[3] + 0x0Cu, (uint16_t)(rd16(m, r->a[3] + 0x0Cu) ^ 0x0100u)); /* 0x01803E eori.w #$100, $c(a3) */
    r->d[6] = 0x0u;                                                    /* 0x018044 moveq #$0, d6 */
    r->d[7] = 0x0u;                                                    /* 0x018046 moveq #$0, d7 */
L_018048:
    if (rd8(m, r->a[4] + 0x06u) != 0u) goto L_018054;                  /* 0x018048..0x01804C tst.b $6(a4) ; bne.b $18054 */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFEu));         /* 0x01804E bclr.b #$0, $3(a2) */
L_018054:
    if ((uint16_t)r->d[7] != 0u) goto L_0181A4;                        /* 0x018054..0x018056 tst.w d7 ; bne.w $181a4 */
    if (rd8(m, r->a[4] + 0x06u) != 0x01u) goto L_0180E4;               /* 0x01805A..0x018060 cmpi.b #$1, $6(a4) ; bne.w $180e4 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x04u));             /* 0x018064 move.w $4(a1), d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_018072;             /* 0x018068..0x01806E btst.b #$0, $c(a2) ; bne.b $18072 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x018070 neg.w d0 */
L_018072:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x04u))); /* 0x018072 add.w $4(a2), d0 */
    wr16(m, r->a[3] + 0x04u, (uint16_t)r->d[0]);                       /* 0x018076 move.w d0, $4(a3) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x08u));                  /* 0x01807A move.w $8(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[1] + 0x06u))); /* 0x01807E add.w $6(a1), d0 */
    wr16(m, r->a[3] + 0x08u, (uint16_t)r->d[0]);                       /* 0x018082 move.w d0, $8(a3) */
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) & 0xFBu));         /* 0x018086 bclr.b #$2, $2(a2) */
    wr8(m, r->a[3] + 0x01u, (uint8_t)(rd8(m, r->a[3] + 0x01u) & 0xEFu)); /* 0x01808C bclr.b #$4, $1(a3) */
    wr16(m, r->a[3] + 0x1Au, 0x0029u);                                 /* 0x018092 move.w #$29, $1a(a3) */
    wr16(m, r->a[3] + 0x84u, rd16(m, r->a[3] + 0x0Cu));                /* 0x018098 move.w $c(a3), $84(a3) */
    r->d[0] = set_word(r->d[0], 0x0032u);                              /* 0x01809E move.w #$32, d0 */
    push_long(m, r, 0x0180A6u);                                        /* 0x0180A2 jsr $7c68.w */
    if (add_damage(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x003Cu);                              /* 0x0180A6 move.w #$3c, d0 */
    push_long(m, r, 0x0180AEu);                                        /* 0x0180AA jsr $7c6e.w */
    if (Kk_007C6E(m, r) < 0) return -1;
    push_long(m, r, r->a[3]);                                          /* 0x0180AE move.l a3, -(a7) */
    push_word(m, r, rd16(m, r->a[3] + 0x14u));                         /* 0x0180B0 move.w $14(a3), -(a7) */
    push_long(m, r, 0x0180B8u);                                        /* 0x0180B4 jsr $c34.w */
    if (restart_task(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x0180B8 addq.l #$6, a7 */
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                          /* 0x0180BA move.w $bc(a2), $1c(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x0180C0 move.w $20(a2), $1e(a2) */
    r->d[7] = 0xFFFFFFFFu;                                             /* 0x0180C6 moveq #$ff, d7 */
    wr8(m, r->a[5] + 0x3C25u, 0xFFu);                                  /* 0x0180C8 st.b $3c25(a5) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x56u));             /* 0x0180CC move.w $56(a3), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[3] + 0x0Cu));             /* 0x0180D0 move.w $c(a3), d1 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[3] + 0x04u));             /* 0x0180D4 move.w $4(a3), d2 */
    push_long(m, r, r->a[1]);                                          /* 0x0180D8 movem.l a1, -(a7) */
    push_long(m, r, 0x0180E0u);                                        /* 0x0180DC jsr $75cc.w */
    if (Kk_0075CC(m, r) < 0) return -1;
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x0180E0 movem.l (a7)+, a1 */
    r->a[7] += 4u;
L_0180E4:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x0180E4 move.w $0(a4), d0 */
    if ((uint16_t)r->d[0] != rd16(m, a2 + 0x62u)) goto L_0180FA;       /* 0x0180E8..0x0180EC cmp.w $62(a2), d0 ; bne.b $180fa */
    r->a[1] += 0x0Cu;                                                  /* 0x0180EE lea.l $c(a1), a1 */
    if ((int16_t)rd16(m, r->a[1]) >= 0) goto L_0180FA;                 /* 0x0180F2..0x0180F4 tst.w (a1) ; bpl.b $180fa */
    r->a[1] = rd32(m, r->a[1] + 0x02u);                                /* 0x0180F6 movea.l $2(a1), a1 */
L_0180FA:
    wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x08u));                     /* 0x0180FA move.w $8(a1), $1c(a2) */
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x018100 movea.l $aa(a2), a0 */
    push_long(m, r, 0x018108u);                                        /* 0x018104 jsr $75f8.w */
    if (Kk_0075F8(m, r) < 0) return -1;
    if ((uint16_t)r->d[7] != 0u) goto L_0181CA;                        /* 0x018108..0x01810A tst.w d7 ; bne.w $181ca */
    if ((rd8(m, a2 + 0x03u) & 0x01u) != 0u) goto L_0181A4;             /* 0x01810E..0x018114 btst.b #$0, $3(a2) ; bne.w $181a4 */
    if (rd8(m, r->a[4] + 0x06u) != 0x02u) goto L_0181A4;               /* 0x018118..0x01811E cmpi.b #$2, $6(a4) ; bne.w $181a4 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x0Cu);            /* 0x018122 move.b $c(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0001u)); /* 0x018126 andi.w #$1, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x01812A swap d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x14u));             /* 0x01812C move.w $14(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0006u)); /* 0x018130 subq.w #$6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x000Eu)); /* 0x018132 addi.w #$e, d0 */
    r->d[2] = set_word(r->d[2], rd16(m, a2 + 0xAEu));                  /* 0x018136 move.w $ae(a2), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, a2 + 0x08u));                  /* 0x01813A move.w $8(a2), d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0040u)); /* 0x01813E addi.w #$40, d3 */
    push_long(m, r, r->a[1]);                                          /* 0x018142 movem.l a1, -(a7) */
    push_long(m, r, 0x01814Cu);                                        /* 0x018146 jsr $3d3ee.l */
    if (Kk_03D3EE(m, r) < 0) return -1;
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x01814C movem.l (a7)+, a1 */
    r->a[7] += 4u;
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x01u));         /* 0x018150 bset.b #$0, $3(a2) */
    push_long(m, r, r->a[1]);                                          /* 0x018156 movem.l a1, -(a7) */
    r->a[0] = r->a[4];                                                 /* 0x01815A movea.l a4, a0 */
    r->a[1] = rd32(m, a2 + 0x6Cu);                                     /* 0x01815C movea.l $6c(a2), a1 */
    push_long(m, r, 0x018166u);                                        /* 0x018160 jsr $3cf3e.l */
    if (Kk_03CF3E(m, r) < 0) return -1;
    a2 = r->a[2]; /* the callee leaves A2 = +0x6C of the victim (normally this fighter) */
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x018166 movem.l (a7)+, a1 */
    r->a[7] += 4u;
    if (play_sound(m, r, 0xDFu, 0x018178u) < 0) return -1;             /* 0x01816A..0x018178 jsr $7c16.l, sound 0xDF */
    if (play_sound(m, r, 0xA9u, 0x01818Au) < 0) return -1;             /* 0x01817C..0x01818A jsr $7c16.l, sound 0xA9 */
    if ((uint16_t)r->d[6] != 0u) goto L_0181A4;                        /* 0x01818E..0x018190 tst.w d6 ; bne.b $181a4 */
    if ((int16_t)rd16(m, r->a[3] + 0x60u) >= 0) goto L_0181A4;         /* 0x018192..0x018196 tst.w $60(a3) ; bpl.b $181a4 */
    wr16(m, a2 + 0x64u, 0x001Eu);                                      /* 0x018198 move.w #$1e, $64(a2) */
    wr8(m, r->a[5] + 0x139Au, 0xFFu);                                  /* 0x01819E st.b $139a(a5) */
    r->d[6] = 0xFFFFFFFFu;                                             /* 0x0181A2 moveq #$ff, d6 */
L_0181A4:
    push_long(m, r, r->a[3]);                                          /* 0x0181A4 movem.l d6/a1/a3, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x0181ACu);                                        /* 0x0181A8 jsr $66de.w (yields inside) */
    r->pc = 0x0066DEu;
    return 0;
L_0181AC:
    r->d[6] = rd32(m, r->a[7]);                                        /* 0x0181AC movem.l (a7)+, d6/a1/a3 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_018048;                   /* 0x0181B0..0x0181B4 cmpi.w #$ffff, d7 ; bne.w $18048 */
    r->d[7] = 0xFFFFFFFEu;                                             /* 0x0181B8 moveq #$fe, d7 */
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) & 0xFBu));         /* 0x0181BA bclr.b #$2, $2(a2) */
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                          /* 0x0181C0..0x0181C6 move.w $bc(a2), $1c(a2) ; bra.w $18048 */
    goto L_018048;
L_0181CA:
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x0181CA bclr.b #$2, $3(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFEu));         /* 0x0181D0 bclr.b #$0, $3(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x0181D6 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x0181DA clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x0181DE clr.l $3c(a2) */
L_0181E2:
    if ((int32_t)rd32(m, a2 + 0x08u) > 0) goto L_0181EC;               /* 0x0181E2..0x0181E6 tst.l $8(a2) ; bgt.b $181ec */
    r->pc = 0x005A70u; return 0;                                       /* 0x0181E8 jmp $5a70.w */
L_0181EC:
    if (rd32(m, a2 + 0x40u) != 0u) goto L_018204;                      /* 0x0181EC..0x0181F0 tst.l $40(a2) ; bne.b $18204 */
    if (rd8(m, r->a[4] + 0x06u) != 0x03u) goto L_018204;               /* 0x0181F2..0x0181F8 cmpi.b #$3, $6(a4) ; bne.b $18204 */
    wr16(m, a2 + 0x08u, (uint16_t)(rd16(m, a2 + 0x08u) + 0x0001u));    /* 0x0181FA addq.w #$1, $8(a2) */
    wr32(m, a2 + 0x40u, rd32(m, a2 + 0x50u));                          /* 0x0181FE move.l $50(a2), $40(a2) */
L_018204:
    push_long(m, r, 0x018208u);                                        /* 0x018204 jsr $66de.w (yields inside) */
    r->pc = 0x0066DEu;
    return 0;
L_018208:
    goto L_0181E2;                                                     /* 0x018208 bra.b $181e2 */
}
