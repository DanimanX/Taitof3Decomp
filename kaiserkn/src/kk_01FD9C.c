/* ROM 0x01FD9C: throw 0x4E: the fighter A2 holds its opponent A3 and carries it along with the position table A1; the script (A4+6)
 * marks the hit (2), the damage (1) and the release (3). 0x01FF94 steps that table, 0x01FFB2 sets the frame time from it. */
#include "kk_auto.h"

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

/* ROM 0x01FF94 */
static int sKk_01FF94(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x01FF94 move.w $0(a4), d0 */
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a2 + 0x62u)) goto L_01FFB2; /* 0x01FF98..0x01FF9C cmp.w $62(a2), d0 ; bgt.b $1ffb2 */
    r->a[1] += 0x0Cu;                                                  /* 0x01FF9E lea.l $c(a1), a1 */
    r->d[7] = 0x0u;                                                    /* 0x01FFA2 moveq #$0, d7 */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFEu));         /* 0x01FFA4 bclr.b #$0, $3(a2) */
    if ((int16_t)rd16(m, r->a[1]) >= 0) goto L_01FFB2;                 /* 0x01FFAA..0x01FFAC tst.w (a1) ; bpl.b $1ffb2 */
    r->a[1] = rd32(m, r->a[1] + 0x02u);                                /* 0x01FFAE movea.l $2(a1), a1 */
L_01FFB2:
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_01FFD6;             /* 0x01FFB2..0x01FFB8 btst.b #$0, $c(a2) ; beq.b $1ffd6 */
    wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x08u));                     /* 0x01FFBA move.w $8(a1), $1c(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x615Eu));           /* 0x01FFC0 move.w $615e(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00A0u)); /* 0x01FFC4 addi.w #$a0, d0 */
    if ((int16_t)(uint16_t)r->d[0] <= (int16_t)rd16(m, a2 + 0x04u)) goto L_01FFF0; /* 0x01FFC8..0x01FFCC cmp.w $4(a2), d0 ; ble.b $1fff0 */
    wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x0Au));                     /* 0x01FFCE..0x01FFD4 move.w $a(a1), $1c(a2) ; bra.b $1fff0 */
    goto L_01FFF0;
L_01FFD6:
    wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x08u));                     /* 0x01FFD6 move.w $8(a1), $1c(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x615Eu));           /* 0x01FFDC move.w $615e(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00A0u)); /* 0x01FFE0 addi.w #$a0, d0 */
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a2 + 0x04u)) goto L_01FFF0; /* 0x01FFE4..0x01FFE8 cmp.w $4(a2), d0 ; bgt.b $1fff0 */
    wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x0Au));                     /* 0x01FFEA move.w $a(a1), $1c(a2) */
L_01FFF0:
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x01FFF0..0x01FFF4 movea.l $aa(a2), a0 ; jmp $75f8.w */
    r->pc = 0x0075F8u; return Kk_0075F8(m, r);
}

/* ROM 0x01FFB2 */
static int sKk_01FFB2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_01FFD6;             /* 0x01FFB2..0x01FFB8 btst.b #$0, $c(a2) ; beq.b $1ffd6 */
    wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x08u));                     /* 0x01FFBA move.w $8(a1), $1c(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x615Eu));           /* 0x01FFC0 move.w $615e(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00A0u)); /* 0x01FFC4 addi.w #$a0, d0 */
    if ((int16_t)(uint16_t)r->d[0] <= (int16_t)rd16(m, a2 + 0x04u)) goto L_01FFF0; /* 0x01FFC8..0x01FFCC cmp.w $4(a2), d0 ; ble.b $1fff0 */
    wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x0Au));                     /* 0x01FFCE..0x01FFD4 move.w $a(a1), $1c(a2) ; bra.b $1fff0 */
    goto L_01FFF0;
L_01FFD6:
    wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x08u));                     /* 0x01FFD6 move.w $8(a1), $1c(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x615Eu));           /* 0x01FFDC move.w $615e(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00A0u)); /* 0x01FFE0 addi.w #$a0, d0 */
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a2 + 0x04u)) goto L_01FFF0; /* 0x01FFE4..0x01FFE8 cmp.w $4(a2), d0 ; bgt.b $1fff0 */
    wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x0Au));                     /* 0x01FFEA move.w $a(a1), $1c(a2) */
L_01FFF0:
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x01FFF0..0x01FFF4 movea.l $aa(a2), a0 ; jmp $75f8.w */
    r->pc = 0x0075F8u; return Kk_0075F8(m, r);
}

int Kk_01FD9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01FF8Cu: goto L_01FF8C;
    default: goto L_01FD9C;
    }
L_01FD9C:
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xF7u));         /* 0x01FD9C bclr.b #$3, $3(a2) */
    wr16(m, r->a[3] + 0x1Au, 0x0028u);                                 /* 0x01FDA2 move.w #$28, $1a(a3) */
    wr16(m, a2 + 0x5Au, 0x004Eu);                                      /* 0x01FDA8 move.w #$4e, $5a(a2) */
    wr16(m, r->a[3] + 0x5Au, 0u);                                      /* 0x01FDAE clr.w $5a(a3) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01FDB2 move.w #$b, $10(a2) */
    wr16(m, r->a[3] + 0x10u, 0x000Au);                                 /* 0x01FDB8 move.w #$a, $10(a3) */
    wr16(m, a2 + 0xB0u, 0xFFA8u);                                      /* 0x01FDBE move.w #$ffa8, $b0(a2) */
    wr16(m, a2 + 0xB2u, 0x0018u);                                      /* 0x01FDC4 move.w #$18, $b2(a2) */
    wr16(m, a2 + 0xB4u, 0x000Eu);                                      /* 0x01FDCA move.w #$e, $b4(a2) */
    wr16(m, a2 + 0xBEu, 0x00DFu);                                      /* 0x01FDD0 move.w #$df, $be(a2) */
    wr32(m, a2 + 0xB8u, 0x1FD96u);                                     /* 0x01FDD6 move.l #$1fd96, $b8(a2) */
    push_long(m, r, 0x01FDE2u);                                        /* 0x01FDDE jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    push_long(m, r, r->d[0]);                                          /* 0x01FDE2 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x14u));             /* 0x01FDE6 move.w $14(a3), d0 */
    push_long(m, r, 0x01FDF0u);                                        /* 0x01FDEA jsr $7c2e.l */
    if (Kk_007C2E(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x01FDF0 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    wr8(m, r->a[3], (uint8_t)(rd8(m, r->a[3]) | 0x04u));               /* 0x01FDF4 bset.b #$2, $0(a3) */
    wr8(m, r->a[3] + 0x01u, (uint8_t)(rd8(m, r->a[3] + 0x01u) & 0xEFu)); /* 0x01FDFA bclr.b #$4, $1(a3) */
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) | 0x04u));         /* 0x01FE00 bset.b #$2, $2(a2) */
    wr8(m, r->a[3] + 0x02u, (uint8_t)(rd8(m, r->a[3] + 0x02u) & 0xEFu)); /* 0x01FE06 bclr.b #$4, $2(a3) */
    wr32(m, r->a[3] + 0x04u, rd32(m, a2 + 0x04u));                     /* 0x01FE0C move.l $4(a2), $4(a3) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01FE12 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01FE16 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01FE1A clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01FE1E clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01FE22 clr.w $62(a2) */
    wr16(m, a2 + 0x1Eu, 0u);                                           /* 0x01FE26 clr.w $1e(a2) */
    r->d[6] = 0x0u;                                                    /* 0x01FE2A moveq #$0, d6 */
    r->d[7] = 0x0u;                                                    /* 0x01FE2C moveq #$0, d7 */
    r->d[0] = set_word(r->d[0], 0x001Eu);                              /* 0x01FE2E move.w #$1e, d0 */
    push_long(m, r, 0x01FE36u);                                        /* 0x01FE32 jsr $7c68.w */
    if (add_damage(m, r) < 0) return -1;
L_01FE36:
    if (rd16(m, a2 + 0x5Eu) == 0u) goto L_01FE4A;                      /* 0x01FE36..0x01FE3A tst.w $5e(a2) ; beq.b $1fe4a */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01FE3C clr.w $5e(a2) */
    push_long(m, r, 0x01FE44u);                                        /* 0x01FE40 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    r->a[0] = rd32(m, a2 + 0x78u);                                     /* 0x01FE44 movea.l $78(a2), a0 */
    r->pc = r->a[0];                                                   /* 0x01FE48 jmp (a0) */
    return 0;
L_01FE4A:
    if ((uint16_t)r->d[6] != 0u) goto L_01FF80;                        /* 0x01FE4A..0x01FE4C tst.w d6 ; bne.w $1ff80 */
    if (rd8(m, r->a[4] + 0x06u) != 0x03u) goto L_01FED0;               /* 0x01FE50..0x01FE56 cmpi.b #$3, $6(a4) ; bne.b $1fed0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x04u));             /* 0x01FE58 move.w $4(a1), d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_01FE66;             /* 0x01FE5C..0x01FE62 btst.b #$0, $c(a2) ; bne.b $1fe66 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x01FE64 neg.w d0 */
L_01FE66:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x04u))); /* 0x01FE66 add.w $4(a2), d0 */
    wr16(m, r->a[3] + 0x04u, (uint16_t)r->d[0]);                       /* 0x01FE6A move.w d0, $4(a3) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x08u));                  /* 0x01FE6E move.w $8(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[1] + 0x06u))); /* 0x01FE72 add.w $6(a1), d0 */
    wr16(m, r->a[3] + 0x08u, (uint16_t)r->d[0]);                       /* 0x01FE76 move.w d0, $8(a3) */
    push_long(m, r, r->a[3]);                                          /* 0x01FE7A move.l a3, -(a7) */
    push_word(m, r, rd16(m, r->a[3] + 0x14u));                         /* 0x01FE7C move.w $14(a3), -(a7) */
    push_long(m, r, 0x01FE84u);                                        /* 0x01FE80 jsr $c34.w */
    if (restart_task(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x01FE84 addq.l #$6, a7 */
    r->d[2] = rd32(m, r->a[4] - 0x04u);                                /* 0x01FE86 move.l -$4(a4), d2 */
    if (r->d[2] == 0u) goto L_01FE92;                                  /* 0x01FE8A beq.b $1fe92 */
    r->a[4] -= 0x1Au;                                                  /* 0x01FE8C..0x01FE90 lea.l -$1a(a4), a4 ; bra.b $1fe96 */
    goto L_01FE96;
L_01FE92:
    r->a[4] -= 0x10u;                                                  /* 0x01FE92 lea.l -$10(a4), a4 */
L_01FE96:
    push_long(m, r, 0x01FE9Au);                                        /* 0x01FE96 jsr $1ffb2(pc) */
    if (sKk_01FFB2(m, r) < 0) return -1;
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) & 0xFBu));         /* 0x01FE9A bclr.b #$2, $2(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFEu));         /* 0x01FEA0 bclr.b #$0, $3(a2) */
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                          /* 0x01FEA6 move.w $bc(a2), $1c(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x01FEAC move.w $20(a2), $1e(a2) */
    wr8(m, r->a[5] + 0x3C25u, 0xFFu);                                  /* 0x01FEB2 st.b $3c25(a5) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01FEB6 clr.w $5e(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x56u));             /* 0x01FEBA move.w $56(a3), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[3] + 0x0Cu));             /* 0x01FEBE move.w $c(a3), d1 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[3] + 0x04u));             /* 0x01FEC2 move.w $4(a3), d2 */
    push_long(m, r, 0x01FECAu);                                        /* 0x01FEC6 jsr $75cc.w */
    if (Kk_0075CC(m, r) < 0) return -1;
    r->d[6] = 0xFFFFFFFFu;                                             /* 0x01FECA..0x01FECC moveq #$ff, d6 ; bra.w $1ff80 */
    goto L_01FF80;
L_01FED0:
    if ((uint16_t)r->d[7] != 0u) goto L_01FF08;                        /* 0x01FED0..0x01FED2 tst.w d7 ; bne.b $1ff08 */
    if (rd8(m, r->a[4] + 0x06u) != 0x01u) goto L_01FF08;               /* 0x01FED4..0x01FEDA cmpi.b #$1, $6(a4) ; bne.b $1ff08 */
    r->a[0] = r->a[4];                                                 /* 0x01FEDC movea.l a4, a0 */
    push_long(m, r, r->a[1]);                                          /* 0x01FEDE movem.l a1, -(a7) */
    r->a[1] = rd32(m, a2 + 0x6Cu);                                     /* 0x01FEE2 movea.l $6c(a2), a1 */
    push_long(m, r, 0x01FEECu);                                        /* 0x01FEE6 jsr $3cf3e.l */
    if (Kk_03CF3E(m, r) < 0) return -1;
    a2 = r->a[2]; /* the callee leaves A2 = +0x6C of the victim (normally this fighter) */
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x01FEEC movem.l (a7)+, a1 */
    r->a[7] += 4u;
    r->d[7] = 0xFFFFFFFFu;                                             /* 0x01FEF0 moveq #$ff, d7 */
    if (rd8(m, r->a[5] + 0x139Au) != 0u) goto L_01FF08;                /* 0x01FEF2..0x01FEF6 tst.b $139a(a5) ; bne.b $1ff08 */
    if ((int16_t)rd16(m, r->a[3] + 0x60u) >= 0) goto L_01FF08;         /* 0x01FEF8..0x01FEFC tst.w $60(a3) ; bpl.b $1ff08 */
    wr16(m, a2 + 0x64u, 0x001Eu);                                      /* 0x01FEFE move.w #$1e, $64(a2) */
    wr8(m, r->a[5] + 0x139Au, 0xFFu);                                  /* 0x01FF04 st.b $139a(a5) */
L_01FF08:
    if ((rd8(m, a2 + 0x03u) & 0x01u) != 0u) goto L_01FF7C;             /* 0x01FF08..0x01FF0E btst.b #$0, $3(a2) ; bne.b $1ff7c */
    if (rd8(m, r->a[4] + 0x06u) != 0x02u) goto L_01FF7C;               /* 0x01FF10..0x01FF16 cmpi.b #$2, $6(a4) ; bne.b $1ff7c */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x0Cu);            /* 0x01FF18 move.b $c(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0001u)); /* 0x01FF1C andi.w #$1, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x01FF20 swap d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x14u));             /* 0x01FF22 move.w $14(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0006u)); /* 0x01FF26 subq.w #$6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0xB4u))); /* 0x01FF28 add.w $b4(a2), d0 */
    r->d[2] = set_word(r->d[2], rd16(m, a2 + 0xB0u));                  /* 0x01FF2C move.w $b0(a2), d2 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_01FF3A;             /* 0x01FF30..0x01FF36 btst.b #$0, $c(a2) ; bne.b $1ff3a */
    r->d[2] = set_word(r->d[2], (uint16_t)(0u - (uint16_t)r->d[2]));   /* 0x01FF38 neg.w d2 */
L_01FF3A:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + rd16(m, a2 + 0x04u))); /* 0x01FF3A add.w $4(a2), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, a2 + 0xB2u));                  /* 0x01FF3E move.w $b2(a2), d3 */
    push_long(m, r, r->a[1]);                                          /* 0x01FF42 movem.l a1, -(a7) */
    push_long(m, r, 0x01FF4Cu);                                        /* 0x01FF46 jsr $3d3ee.l */
    if (Kk_03D3EE(m, r) < 0) return -1;
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x01FF4C movem.l (a7)+, a1 */
    r->a[7] += 4u;
    push_long(m, r, r->d[0]);                                          /* 0x01FF50 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0xBEu));                  /* 0x01FF54 move.w $be(a2), d0 */
    push_long(m, r, 0x01FF5Eu);                                        /* 0x01FF58 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x01FF5E movem.l (a7)+, d0 */
    r->a[7] += 4u;
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x01u));         /* 0x01FF62 bset.b #$0, $3(a2) */
    r->d[0] = set_word(r->d[0], 0x0008u);                              /* 0x01FF68 move.w #$8, d0 */
    push_long(m, r, 0x01FF70u);                                        /* 0x01FF6C jsr $7c68.w */
    if (add_damage(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x0005u);                              /* 0x01FF70 move.w #$5, d0 */
    push_long(m, r, 0x01FF78u);                                        /* 0x01FF74 jsr $7c6e.w */
    if (Kk_007C6E(m, r) < 0) return -1;
    push_long(m, r, 0x01FF7Cu);                                        /* 0x01FF78 jsr $7bc2.w */
    if (Kk_007BC2(m, r) < 0) return -1;
L_01FF7C:
    push_long(m, r, 0x01FF80u);                                        /* 0x01FF7C jsr $1ff94(pc) */
    if (sKk_01FF94(m, r) < 0) return -1;
L_01FF80:
    push_long(m, r, 0x01FF84u);                                        /* 0x01FF80 jsr $7b8a.w */
    if (Kk_007B8A(m, r) < 0) return -1;
    push_long(m, r, r->a[3]);                                          /* 0x01FF84 movem.l d6/a1/a3, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x01FF8Cu);                                        /* 0x01FF88 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01FF8C:
    r->d[6] = rd32(m, r->a[7]);                                        /* 0x01FF8C movem.l (a7)+, d6/a1/a3 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    goto L_01FE36;                                                     /* 0x01FF90 bra.w $1fe36 */
}
