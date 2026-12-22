/* ROM 0x0121A6: execute fighter throw/slam sequence with anim script loop, opponent repositioning, defender task respawn, and exit to 0x005D4A. */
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

int Kk_0121A6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x0122C2u: goto L_0122C2;
    case 0x01232Cu: goto L_01232C;
    default: goto L_0121A6;
    }
L_0121A6:
    wr16(m, a2 + 0x5Au, 0x0063u);                                      /* 0x0121A6 move.w #$63, $5a(a2) */
    push_long(m, r, 0x0121B0u);                                        /* 0x0121AC jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    push_long(m, r, r->d[0]);                                          /* 0x0121B0 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x14u));             /* 0x0121B4 move.w $14(a3), d0 */
    push_long(m, r, 0x0121BEu);                                        /* 0x0121B8 jsr $7c2e.l */
    if (Kk_007C2E(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x0121BE movem.l (a7)+, d0 */
    r->a[7] += 4u;
    if (play_sound(m, r, 0x39u, 0x0121D0u) < 0) return -1;             /* 0x0121C2..0x0121D0 jsr $7c16.l, sound 0x39 */
    wr8(m, r->a[3], (uint8_t)(rd8(m, r->a[3]) | 0x04u));               /* 0x0121D4 bset.b #$2, $0(a3) */
    wr8(m, r->a[3], (uint8_t)(rd8(m, r->a[3]) | 0x01u));               /* 0x0121DA bset.b #$0, $0(a3) */
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) | 0x04u));         /* 0x0121E0 bset.b #$2, $2(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x0121E6 bclr.b #$2, $3(a2) */
    wr32(m, r->a[3] + 0x04u, rd32(m, a2 + 0x04u));                     /* 0x0121EC move.l $4(a2), $4(a3) */
    wr16(m, a2 + 0x08u, (uint16_t)(rd16(m, a2 + 0x08u) + 0x0008u));    /* 0x0121F2 addq.w #$8, $8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x0121F6 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x0121FA clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x0121FE clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x012202 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x012206 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01220A move.w #$b, $10(a2) */
    wr16(m, r->a[3] + 0x10u, 0x000Au);                                 /* 0x012210 move.w #$a, $10(a3) */
    wr16(m, r->a[3] + 0x0Cu, rd16(m, a2 + 0x0Cu));                     /* 0x012216 move.w $c(a2), $c(a3) */
    wr16(m, a2 + 0x1Eu, 0u);                                           /* 0x01221C clr.w $1e(a2) */
    r->d[7] = 0x0u;                                                    /* 0x012220 moveq #$0, d7 */
L_012222:
    if (rd8(m, r->a[4] + 0x06u) == 0x02u) goto L_0122E0;               /* 0x012222..0x012228 cmpi.b #$2, $6(a4) ; beq.w $122e0 */
    if ((uint16_t)r->d[7] != 0u) goto L_0122A0;                        /* 0x01222C..0x01222E tst.w d7 ; bne.w $122a0 */
    if (rd8(m, r->a[4] + 0x06u) != 0x01u) goto L_012284;               /* 0x012232..0x012238 cmpi.b #$1, $6(a4) ; bne.b $12284 */
    wr16(m, r->a[3] + 0x1Au, 0x0034u);                                 /* 0x01223A move.w #$34, $1a(a3) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x04u));             /* 0x012240 move.w $4(a1), d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_01224E;             /* 0x012244..0x01224A btst.b #$0, $c(a2) ; bne.b $1224e */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x01224C neg.w d0 */
L_01224E:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x04u))); /* 0x01224E add.w $4(a2), d0 */
    wr16(m, r->a[3] + 0x04u, (uint16_t)r->d[0]);                       /* 0x012252 move.w d0, $4(a3) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x08u));                  /* 0x012256 move.w $8(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[1] + 0x06u))); /* 0x01225A add.w $6(a1), d0 */
    wr16(m, r->a[3] + 0x08u, (uint16_t)r->d[0]);                       /* 0x01225E move.w d0, $8(a3) */
    r->d[0] = set_word(r->d[0], 0x000Au);                              /* 0x012262 move.w #$a, d0 */
    push_long(m, r, 0x01226Au);                                        /* 0x012266 jsr $7c68.w */
    if (add_damage(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x0014u);                              /* 0x01226A move.w #$14, d0 */
    push_long(m, r, 0x012272u);                                        /* 0x01226E jsr $7c6e.w */
    if (Kk_007C6E(m, r) < 0) return -1;
    push_long(m, r, r->a[3]);                                          /* 0x012272 move.l a3, -(a7) */
    push_word(m, r, rd16(m, r->a[3] + 0x14u));                         /* 0x012274 move.w $14(a3), -(a7) */
    push_long(m, r, 0x01227Cu);                                        /* 0x012278 jsr $c34.w */
    if (restart_task(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x01227C addq.l #$6, a7 */
    r->d[7] = 0xFFFFFFFFu;                                             /* 0x01227E moveq #$ff, d7 */
    wr8(m, r->a[5] + 0x3C25u, 0xFFu);                                  /* 0x012280 st.b $3c25(a5) */
L_012284:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x012284 move.w $0(a4), d0 */
    if ((uint16_t)r->d[0] != rd16(m, a2 + 0x62u)) goto L_012292;       /* 0x012288..0x01228C cmp.w $62(a2), d0 ; bne.b $12292 */
    r->a[1] += 0x0Cu;                                                  /* 0x01228E lea.l $c(a1), a1 */
L_012292:
    wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x08u));                     /* 0x012292 move.w $8(a1), $1c(a2) */
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x012298 movea.l $aa(a2), a0 */
    push_long(m, r, 0x0122A0u);                                        /* 0x01229C jsr $75f8.w */
    if (Kk_0075F8(m, r) < 0) return -1;
L_0122A0:
    if (rd16(m, a2 + 0x62u) != 0x000Bu) goto L_0122BA;                 /* 0x0122A0..0x0122A6 cmpi.w #$b, $62(a2) ; bne.b $122ba */
    if (play_sound(m, r, 0xB2u, 0x0122B6u) < 0) return -1;             /* 0x0122A8..0x0122B6 jsr $7c16.l, sound 0xB2 */
L_0122BA:
    push_long(m, r, r->a[3]);                                          /* 0x0122BA movem.l a1/a3, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, 0x0122C2u);                                        /* 0x0122BE jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_0122C2:
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x0122C2 movem.l (a7)+, a1/a3 */
    r->a[3] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_012222;                   /* 0x0122C6..0x0122CA cmpi.w #$ffff, d7 ; bne.w $12222 */
    r->d[7] = 0xFFFFFFFEu;                                             /* 0x0122CE moveq #$fe, d7 */
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) & 0xFBu));         /* 0x0122D0 bclr.b #$2, $2(a2) */
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                          /* 0x0122D6..0x0122DC move.w $bc(a2), $1c(a2) ; bra.w $12222 */
    goto L_012222;
L_0122E0:
    wr32(m, a2 + 0x3Cu, 0xA0000u);                                     /* 0x0122E0 move.l #$a0000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFF8000u);                                  /* 0x0122E8 move.l #$ffff8000, $40(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x0122F0 clr.w $54(a2) */
    wr16(m, a2 + 0x6Au, 0x00A2u);                                      /* 0x0122F4 move.w #$a2, $6a(a2) */
L_0122FA:
    if (rd16(m, a2 + 0x54u) != 0u) goto L_01232E;                      /* 0x0122FA..0x0122FE tst.w $54(a2) ; bne.b $1232e */
    if (rd32(m, a2 + 0x08u) == 0u) goto L_01232E;                      /* 0x012300..0x012304 tst.l $8(a2) ; beq.b $1232e */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_012328;                  /* 0x012306..0x01230A tst.b $6(a4) ; beq.b $12328 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x62u));                  /* 0x01230C move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0007u)); /* 0x012310 andi.w #$7, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_012328;                        /* 0x012314 bne.b $12328 */
    if (play_sound(m, r, 0xB2u, 0x012324u) < 0) return -1;             /* 0x012316..0x012324 jsr $7c16.l, sound 0xB2 */
L_012328:
    push_long(m, r, 0x01232Cu);                                        /* 0x012328 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01232C:
    goto L_0122FA;                                                     /* 0x01232C bra.b $122fa */
L_01232E:
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x01232E..0x012334 move.w $20(a2), $1e(a2) ; jmp $5d4a.w */
    r->pc = 0x005D4Au; return 0;
}
