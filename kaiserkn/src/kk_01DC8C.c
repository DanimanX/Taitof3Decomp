/* ROM 0x01DC8C, 0x01DFD6: moves 46 of the fighter move table 0x01CC20. */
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

/* ROM 0x007B64 */
static int sKk_007B64(const f3mem_t *m, f3regs_t *r)
{

    wr16(m, r->a[3] + 0x12u, 0x0010u);                                 /* 0x007B64 move.w #$10, $12(a3) */
    if (rd16(m, r->a[3] + 0x14u) == 0x0006u) goto L_007B76;            /* 0x007B6A..0x007B70 cmpi.w #$6, $14(a3) ; beq.b $7b76 */
    wr16(m, r->a[3] + 0x12u, (uint16_t)(rd16(m, r->a[3] + 0x12u) + 0x0002u)); /* 0x007B72 addq.w #$2, $12(a3) */
L_007B76:
    r->a[1] = 0x08B250u;                                               /* 0x007B76 lea.l $8b250.l, a1 */
    r->a[1] = rd32(m, r->a[1] + (uint32_t)((int32_t)(int16_t)r->d[0] * 4)); /* 0x007B7C movea.l (a1, d0.w * 4), a1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x56u));             /* 0x007B80 move.w $56(a3), d0 */
    r->a[1] = rd32(m, r->a[1] + (uint32_t)((int32_t)(int16_t)r->d[0] * 4)); /* 0x007B84 movea.l (a1, d0.w * 4), a1 */
    r->pc = rd32(m, r->a[7]);                                          /* 0x007B88 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_01DC8C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01DFD6u: goto L_01DFD6;
    case 0x01DDE8u: goto L_01DDE8;
    case 0x01DE4Cu: goto L_01DE4C;
    case 0x01DF9Au: goto L_01DF9A;
    case 0x01DFD4u: goto L_01DFD4;
    default: goto L_01DC8C;
    }
L_01DC8C:
    push_long(m, r, r->d[0]);                                          /* 0x01DC8C movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x14u));             /* 0x01DC90 move.w $14(a3), d0 */
    push_long(m, r, 0x01DC9Au);                                        /* 0x01DC94 jsr $7c2e.l */
    if (Kk_007C2E(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x01DC9A movem.l (a7)+, d0 */
    r->a[7] += 4u;
    wr16(m, r->a[3] + 0x0Cu, rd16(m, a2 + 0x0Cu));                     /* 0x01DC9E move.w $c(a2), $c(a3) */
    wr16(m, r->a[3] + 0x84u, (uint16_t)(rd16(m, r->a[3] + 0x84u) ^ 0x0100u)); /* 0x01DCA4 eori.w #$100, $84(a3) */
    wr16(m, r->a[3] + 0x1Au, 0x003Au);                                 /* 0x01DCAA move.w #$3a, $1a(a3) */
    wr16(m, a2 + 0x5Au, 0x004Au);                                      /* 0x01DCB0 move.w #$4a, $5a(a2) */
    wr16(m, r->a[3] + 0x5Au, 0u);                                      /* 0x01DCB6 clr.w $5a(a3) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01DCBA move.w #$b, $10(a2) */
    wr16(m, r->a[3] + 0x10u, 0x000Au);                                 /* 0x01DCC0 move.w #$a, $10(a3) */
    wr16(m, a2 + 0xB0u, 0x0001u);                                      /* 0x01DCC6 move.w #$1, $b0(a2) */
    wr16(m, a2 + 0xB2u, 0x0040u);                                      /* 0x01DCCC move.w #$40, $b2(a2) */
    push_long(m, r, 0x01DCD6u);                                        /* 0x01DCD2 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr8(m, r->a[3], (uint8_t)(rd8(m, r->a[3]) | 0x04u));               /* 0x01DCD6 bset.b #$2, $0(a3) */
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) | 0x04u));         /* 0x01DCDC bset.b #$2, $2(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xF7u));         /* 0x01DCE2 bclr.b #$3, $3(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01DCE8 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01DCEC clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01DCF0 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01DCF4 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01DCF8 clr.w $62(a2) */
    wr16(m, a2 + 0x1Eu, 0u);                                           /* 0x01DCFC clr.w $1e(a2) */
    wr32(m, a2 + 0xB8u, 0x1DC6Cu);                                     /* 0x01DD00 move.l #$1dc6c, $b8(a2) */
    r->d[6] = 0x0u;                                                    /* 0x01DD08 moveq #$0, d6 */
    r->d[7] = 0x0u;                                                    /* 0x01DD0A moveq #$0, d7 */
L_01DD0C:
    if (rd8(m, r->a[4] + 0x06u) == 0x02u) goto L_01DE00;               /* 0x01DD0C..0x01DD12 cmpi.b #$2, $6(a4) ; beq.w $1de00 */
    if ((uint16_t)r->d[7] != 0u) goto L_01DDE0;                        /* 0x01DD16..0x01DD18 tst.w d7 ; bne.w $1dde0 */
    if (rd8(m, r->a[4] + 0x06u) != 0x01u) goto L_01DD5E;               /* 0x01DD1C..0x01DD22 cmpi.b #$1, $6(a4) ; bne.b $1dd5e */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x04u));             /* 0x01DD24 move.w $4(a1), d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_01DD32;             /* 0x01DD28..0x01DD2E btst.b #$0, $c(a2) ; bne.b $1dd32 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x01DD30 neg.w d0 */
L_01DD32:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x04u))); /* 0x01DD32 add.w $4(a2), d0 */
    wr16(m, r->a[3] + 0x04u, (uint16_t)r->d[0]);                       /* 0x01DD36 move.w d0, $4(a3) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x08u));                  /* 0x01DD3A move.w $8(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[1] + 0x06u))); /* 0x01DD3E add.w $6(a1), d0 */
    wr16(m, r->a[3] + 0x08u, (uint16_t)r->d[0]);                       /* 0x01DD42 move.w d0, $8(a3) */
    push_long(m, r, r->a[3]);                                          /* 0x01DD46 move.l a3, -(a7) */
    push_word(m, r, rd16(m, r->a[3] + 0x14u));                         /* 0x01DD48 move.w $14(a3), -(a7) */
    push_long(m, r, 0x01DD50u);                                        /* 0x01DD4C jsr $c34.w */
    if (restart_task(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x01DD50 addq.l #$6, a7 */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x01DD52 move.w $20(a2), $1e(a2) */
    r->d[7] = 0xFFFFFFFFu;                                             /* 0x01DD58 moveq #$ff, d7 */
    wr8(m, r->a[5] + 0x3C25u, 0xFFu);                                  /* 0x01DD5A st.b $3c25(a5) */
L_01DD5E:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x01DD5E move.w $0(a4), d0 */
    if ((uint16_t)r->d[0] != rd16(m, a2 + 0x62u)) goto L_01DD92;       /* 0x01DD62..0x01DD66 cmp.w $62(a2), d0 ; bne.b $1dd92 */
    r->a[1] += 0x0Cu;                                                  /* 0x01DD68 lea.l $c(a1), a1 */
    if ((int16_t)rd16(m, r->a[1]) >= 0) goto L_01DD74;                 /* 0x01DD6C..0x01DD6E tst.w (a1) ; bpl.b $1dd74 */
    r->a[1] = rd32(m, r->a[1] + 0x02u);                                /* 0x01DD70 movea.l $2(a1), a1 */
L_01DD74:
    if ((uint16_t)r->d[6] != 0u) goto L_01DD92;                        /* 0x01DD74..0x01DD76 tst.w d6 ; bne.b $1dd92 */
    wr32(m, a2 + 0x04u, rd32(m, r->a[3] + 0x04u));                     /* 0x01DD78 move.l $4(a3), $4(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x04u));             /* 0x01DD7E move.w $4(a1), d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_01DD8C;             /* 0x01DD82..0x01DD88 btst.b #$0, $c(a2) ; beq.b $1dd8c */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x01DD8A neg.w d0 */
L_01DD8C:
    wr16(m, a2 + 0x04u, (uint16_t)(rd16(m, a2 + 0x04u) + (uint16_t)r->d[0])); /* 0x01DD8C add.w d0, $4(a2) */
    r->d[6] = 0xFFFFFFFFu;                                             /* 0x01DD90 moveq #$ff, d6 */
L_01DD92:
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x01DD92 movea.l $aa(a2), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x615Eu));           /* 0x01DD96 move.w $615e(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00A0u)); /* 0x01DD9A addi.w #$a0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x04u))); /* 0x01DD9E sub.w $4(a2), d0 */
    if ((int16_t)(uint16_t)r->d[0] > 0x40) goto L_01DDB8;              /* 0x01DDA2..0x01DDA6 cmpi.w #$40, d0 ; bgt.b $1ddb8 */
    if ((int16_t)(uint16_t)r->d[0] >= -0x40) goto L_01DDCE;            /* 0x01DDA8..0x01DDAC cmpi.w #$ffc0, d0 ; bge.b $1ddce */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_01DDC0;             /* 0x01DDAE..0x01DDB4 btst.b #$0, $c(a2) ; bne.b $1ddc0 */
    goto L_01DDC8;                                                     /* 0x01DDB6 bra.b $1ddc8 */
L_01DDB8:
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_01DDC8;             /* 0x01DDB8..0x01DDBE btst.b #$0, $c(a2) ; bne.b $1ddc8 */
L_01DDC0:
    wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x08u));                     /* 0x01DDC0..0x01DDC6 move.w $8(a1), $1c(a2) ; bra.b $1ddce */
    goto L_01DDCE;
L_01DDC8:
    wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x0Au));                     /* 0x01DDC8 move.w $a(a1), $1c(a2) */
L_01DDCE:
    push_long(m, r, 0x01DDD2u);                                        /* 0x01DDCE jsr $75f8.w */
    if (Kk_0075F8(m, r) < 0) return -1;
    push_long(m, r, 0x01DDD6u);                                        /* 0x01DDD2 jsr $7b8a.w */
    if (Kk_007B8A(m, r) < 0) return -1;
    if ((uint16_t)r->d[7] == 0u) goto L_01DDE0;                        /* 0x01DDD6..0x01DDD8 tst.w d7 ; beq.b $1dde0 */
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                          /* 0x01DDDA move.w $bc(a2), $1c(a2) */
L_01DDE0:
    push_long(m, r, r->a[3]);                                          /* 0x01DDE0 movem.l d6/a1/a3, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x01DDE8u);                                        /* 0x01DDE4 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01DDE8:
    r->d[6] = rd32(m, r->a[7]);                                        /* 0x01DDE8 movem.l (a7)+, d6/a1/a3 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_01DD0C;                   /* 0x01DDEC..0x01DDF0 cmpi.w #$ffff, d7 ; bne.w $1dd0c */
    r->d[7] = 0xFFFFFFFEu;                                             /* 0x01DDF4 moveq #$fe, d7 */
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) & 0xFBu));         /* 0x01DDF6..0x01DDFC bclr.b #$2, $2(a2) ; bra.w $1dd0c */
    goto L_01DD0C;
L_01DE00:
    if (play_sound(m, r, 0xADu, 0x01DE0Eu) < 0) return -1;             /* 0x01DE00..0x01DE0E jsr $7c16.l, sound 0xAD */
    wr16(m, a2 + 0x08u, 0x0001u);                                      /* 0x01DE12 move.w #$1, $8(a2) */
    wr32(m, a2 + 0x3Cu, 0x80000u);                                     /* 0x01DE18 move.l #$80000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFC000u);                                  /* 0x01DE20 move.l #$ffffc000, $40(a2) */
    wr16(m, a2 + 0x1Cu, 0u);                                           /* 0x01DE28 clr.w $1c(a2) */
L_01DE2C:
    if (rd32(m, a2 + 0x08u) != 0u) goto L_01DE36;                      /* 0x01DE2C..0x01DE30 tst.l $8(a2) ; bne.b $1de36 */
    r->pc = 0x005A74u; return 0;                                       /* 0x01DE32 jmp $5a74.w */
L_01DE36:
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x08u));                  /* 0x01DE36 move.w $8(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0040u)); /* 0x01DE3A addi.w #$40, d0 */
    if ((int16_t)(uint16_t)r->d[0] >= (int16_t)rd16(m, r->a[3] + 0x08u)) goto L_01DE52; /* 0x01DE3E..0x01DE42 cmp.w $8(a3), d0 ; bge.b $1de52 */
    push_long(m, r, r->a[3]);                                          /* 0x01DE44 movem.l a3, -(a7) */
    push_long(m, r, 0x01DE4Cu);                                        /* 0x01DE48 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01DE4C:
    r->a[3] = rd32(m, r->a[7]);                                        /* 0x01DE4C movem.l (a7)+, a3 */
    r->a[7] += 4u;
    goto L_01DE2C;                                                     /* 0x01DE50 bra.b $1de2c */
L_01DE52:
    push_word(m, r, rd16(m, r->a[3] + 0x14u));                         /* 0x01DE52 move.w $14(a3), -(a7) */
    push_long(m, r, 0x01DE5Au);                                        /* 0x01DE56 jsr $b98.w */
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 0x2u;                                                   /* 0x01DE5A addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], 0x0028u);                              /* 0x01DE5C move.w #$28, d0 */
    push_long(m, r, 0x01DE64u);                                        /* 0x01DE60 jsr $7b64.w */
    if (sKk_007B64(m, r) < 0) return -1;
    r->a[4] += 0x10u;                                                  /* 0x01DE64 lea.l $10(a4), a4 */
    wr16(m, r->a[3] + 0x1Au, 0x0039u);                                 /* 0x01DE68 move.w #$39, $1a(a3) */
    wr16(m, r->a[3] + 0x5Au, 0u);                                      /* 0x01DE6E clr.w $5a(a3) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01DE72 move.w #$b, $10(a2) */
    wr16(m, r->a[3] + 0x10u, 0x000Au);                                 /* 0x01DE78 move.w #$a, $10(a3) */
    wr8(m, r->a[3], (uint8_t)(rd8(m, r->a[3]) | 0x04u));               /* 0x01DE7E bset.b #$2, $0(a3) */
    wr8(m, r->a[3] + 0x01u, (uint8_t)(rd8(m, r->a[3] + 0x01u) & 0xFBu)); /* 0x01DE84 bclr.b #$2, $1(a3) */
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) | 0x04u));         /* 0x01DE8A bset.b #$2, $2(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xF7u));         /* 0x01DE90 bclr.b #$3, $3(a2) */
    wr16(m, r->a[3] + 0x04u, rd16(m, a2 + 0x04u));                     /* 0x01DE96 move.w $4(a2), $4(a3) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01DE9C clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01DEA0 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01DEA4 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01DEA8 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01DEAC clr.w $62(a2) */
    wr16(m, a2 + 0x1Eu, 0u);                                           /* 0x01DEB0 clr.w $1e(a2) */
    wr32(m, a2 + 0xB8u, 0x1DC76u);                                     /* 0x01DEB4 move.l #$1dc76, $b8(a2) */
    r->d[6] = 0x0u;                                                    /* 0x01DEBC moveq #$0, d6 */
    r->d[7] = 0x0u;                                                    /* 0x01DEBE moveq #$0, d7 */
L_01DEC0:
    if (rd8(m, r->a[4] + 0x06u) == 0x02u) goto L_01DFB2;               /* 0x01DEC0..0x01DEC6 cmpi.b #$2, $6(a4) ; beq.w $1dfb2 */
    if ((uint16_t)r->d[7] != 0u) goto L_01DF92;                        /* 0x01DECA..0x01DECC tst.w d7 ; bne.w $1df92 */
    if (rd8(m, r->a[4] + 0x06u) != 0x01u) goto L_01DF36;               /* 0x01DED0..0x01DED6 cmpi.b #$1, $6(a4) ; bne.b $1df36 */
    r->a[0] = r->a[4];                                                 /* 0x01DED8 movea.l a4, a0 */
    push_long(m, r, r->a[1]);                                          /* 0x01DEDA movem.l a1, -(a7) */
    r->a[1] = rd32(m, a2 + 0x6Cu);                                     /* 0x01DEDE movea.l $6c(a2), a1 */
    push_long(m, r, 0x01DEE8u);                                        /* 0x01DEE2 jsr $3cf3e.l */
    if (Kk_03CF3E(m, r) < 0) return -1;
    a2 = r->a[2]; /* the callee leaves A2 = +0x6C of the victim (normally this fighter) */
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x01DEE8 movem.l (a7)+, a1 */
    r->a[7] += 4u;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x04u));             /* 0x01DEEC move.w $4(a1), d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_01DEFA;             /* 0x01DEF0..0x01DEF6 btst.b #$0, $c(a2) ; bne.b $1defa */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x01DEF8 neg.w d0 */
L_01DEFA:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x04u))); /* 0x01DEFA add.w $4(a2), d0 */
    wr16(m, r->a[3] + 0x04u, (uint16_t)r->d[0]);                       /* 0x01DEFE move.w d0, $4(a3) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x08u));                  /* 0x01DF02 move.w $8(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[1] + 0x06u))); /* 0x01DF06 add.w $6(a1), d0 */
    wr16(m, r->a[3] + 0x08u, (uint16_t)r->d[0]);                       /* 0x01DF0A move.w d0, $8(a3) */
    r->d[0] = set_word(r->d[0], 0x0032u);                              /* 0x01DF0E move.w #$32, d0 */
    push_long(m, r, 0x01DF16u);                                        /* 0x01DF12 jsr $7c68.w */
    if (add_damage(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x003Cu);                              /* 0x01DF16 move.w #$3c, d0 */
    push_long(m, r, 0x01DF1Eu);                                        /* 0x01DF1A jsr $7c6e.w */
    if (Kk_007C6E(m, r) < 0) return -1;
    push_long(m, r, r->a[3]);                                          /* 0x01DF1E move.l a3, -(a7) */
    push_word(m, r, rd16(m, r->a[3] + 0x14u));                         /* 0x01DF20 move.w $14(a3), -(a7) */
    push_long(m, r, 0x01DF28u);                                        /* 0x01DF24 jsr $c34.w */
    if (restart_task(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x01DF28 addq.l #$6, a7 */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x01DF2A move.w $20(a2), $1e(a2) */
    r->d[7] = 0xFFFFFFFFu;                                             /* 0x01DF30 moveq #$ff, d7 */
    wr8(m, r->a[5] + 0x3C25u, 0xFFu);                                  /* 0x01DF32 st.b $3c25(a5) */
L_01DF36:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x01DF36 move.w $0(a4), d0 */
    if ((uint16_t)r->d[0] != rd16(m, a2 + 0x62u)) goto L_01DF44;       /* 0x01DF3A..0x01DF3E cmp.w $62(a2), d0 ; bne.b $1df44 */
    r->a[1] += 0x0Cu;                                                  /* 0x01DF40 lea.l $c(a1), a1 */
L_01DF44:
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x01DF44 movea.l $aa(a2), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x615Eu));           /* 0x01DF48 move.w $615e(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00A0u)); /* 0x01DF4C addi.w #$a0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x04u))); /* 0x01DF50 sub.w $4(a2), d0 */
    if ((int16_t)(uint16_t)r->d[0] > 0x40) goto L_01DF6A;              /* 0x01DF54..0x01DF58 cmpi.w #$40, d0 ; bgt.b $1df6a */
    if ((int16_t)(uint16_t)r->d[0] >= -0x40) goto L_01DF80;            /* 0x01DF5A..0x01DF5E cmpi.w #$ffc0, d0 ; bge.b $1df80 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_01DF72;             /* 0x01DF60..0x01DF66 btst.b #$0, $c(a2) ; bne.b $1df72 */
    goto L_01DF7A;                                                     /* 0x01DF68 bra.b $1df7a */
L_01DF6A:
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_01DF7A;             /* 0x01DF6A..0x01DF70 btst.b #$0, $c(a2) ; bne.b $1df7a */
L_01DF72:
    wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x08u));                     /* 0x01DF72..0x01DF78 move.w $8(a1), $1c(a2) ; bra.b $1df80 */
    goto L_01DF80;
L_01DF7A:
    wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x0Au));                     /* 0x01DF7A move.w $a(a1), $1c(a2) */
L_01DF80:
    push_long(m, r, 0x01DF84u);                                        /* 0x01DF80 jsr $75f8.w */
    if (Kk_0075F8(m, r) < 0) return -1;
    push_long(m, r, 0x01DF88u);                                        /* 0x01DF84 jsr $7b8a.w */
    if (Kk_007B8A(m, r) < 0) return -1;
    if ((uint16_t)r->d[7] == 0u) goto L_01DF92;                        /* 0x01DF88..0x01DF8A tst.w d7 ; beq.b $1df92 */
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                          /* 0x01DF8C move.w $bc(a2), $1c(a2) */
L_01DF92:
    push_long(m, r, r->a[3]);                                          /* 0x01DF92 movem.l d6/a1/a3, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x01DF9Au);                                        /* 0x01DF96 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01DF9A:
    r->d[6] = rd32(m, r->a[7]);                                        /* 0x01DF9A movem.l (a7)+, d6/a1/a3 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_01DEC0;                   /* 0x01DF9E..0x01DFA2 cmpi.w #$ffff, d7 ; bne.w $1dec0 */
    r->d[7] = 0xFFFFFFFEu;                                             /* 0x01DFA6 moveq #$fe, d7 */
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) & 0xFBu));         /* 0x01DFA8..0x01DFAE bclr.b #$2, $2(a2) ; bra.w $1dec0 */
    goto L_01DEC0;
L_01DFB2:
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                          /* 0x01DFB2 move.w $bc(a2), $1c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFC000u);                                  /* 0x01DFB8 move.l #$ffffc000, $40(a2) */
L_01DFC0:
    if (rd32(m, a2 + 0x08u) != 0u) goto L_01DFD0;                      /* 0x01DFC0..0x01DFC4 tst.l $8(a2) ; bne.b $1dfd0 */
    wr16(m, a2 + 0x0Cu, (uint16_t)(rd16(m, a2 + 0x0Cu) ^ 0x0100u));    /* 0x01DFC6..0x01DFCC eori.w #$100, $c(a2) ; jmp $5a74.w */
    r->pc = 0x005A74u; return 0;
L_01DFD0:
    push_long(m, r, 0x01DFD4u);                                        /* 0x01DFD0 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01DFD4:
    goto L_01DFC0;                                                     /* 0x01DFD4 bra.b $1dfc0 */
L_01DFD6:
    wr16(m, a2 + 0x5Au, 0x0049u);                                      /* 0x01DFD6 move.w #$49, $5a(a2) */
    push_long(m, r, 0x01DFE0u);                                        /* 0x01DFDC jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    push_long(m, r, 0x01DFE4u);                                        /* 0x01DFE0 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0x30000u);                                     /* 0x01DFE4 move.l #$30000, $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01DFEC clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01DFF0 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01DFF4 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01DFF8 clr.w $62(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x01DFFC clr.w $54(a2) */
    r->pc = 0x01E000u; return 0;
}
