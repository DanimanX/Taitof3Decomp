/* ROM 0x01D6F6, 0x01D930: parts of a fighter move, entered by branches of its neighbours. */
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

/* 0x04D7D6: spark effect of kind D0 at x = D1: sound 0x1ED (0x096D0A plays it only when 0x1398 or
 * 0x3156 of A5 allow it), then falls into 0x04D7E2 */
static int spark(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x01EDu);                                          /* 0x04D7D6 move.w #$1ed, -(a7) */
    push_long(m, r, 0x04D7E0u);                                        /* 0x04D7DA jsr $96d0a.l */
    if ((rd8(m, r->a[5] + 0x1398u) & 0x80u) != 0u || (rd8(m, r->a[5] + 0x3156u) & 0x40u) != 0u) {
        if (Kk_096D1A(m, r) < 0) return -1;
    } else {
        r->a[7] += 4u;                                                 /* 0x096D18 rts (not run in this copy, not counted here: validated in another file) */
    }
    r->a[7] += 2u;                                                     /* 0x04D7E0 addq.l #$2, a7 */
    return Kk_04D7E2(m, r);
}

int Kk_01D6F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01D930u: goto L_01D930;
    case 0x01D918u: goto L_01D918;
    default: goto L_01D6F6;
    }
L_01D6F6:
    push_long(m, r, r->d[0]);                                          /* 0x01D6F6 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x14u));             /* 0x01D6FA move.w $14(a3), d0 */
    push_long(m, r, 0x01D704u);                                        /* 0x01D6FE jsr $7c2e.l */
    if (Kk_007C2E(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x01D704 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    wr16(m, r->a[3] + 0x0Cu, rd16(m, a2 + 0x0Cu));                     /* 0x01D708 move.w $c(a2), $c(a3) */
    wr16(m, r->a[3] + 0x1Au, 0x0039u);                                 /* 0x01D70E move.w #$39, $1a(a3) */
    wr16(m, a2 + 0x5Au, 0x004Du);                                      /* 0x01D714 move.w #$4d, $5a(a2) */
    wr16(m, r->a[3] + 0x5Au, 0u);                                      /* 0x01D71A clr.w $5a(a3) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01D71E move.w #$b, $10(a2) */
    wr16(m, r->a[3] + 0x10u, 0x000Au);                                 /* 0x01D724 move.w #$a, $10(a3) */
    wr16(m, a2 + 0xB0u, 0u);                                           /* 0x01D72A clr.w $b0(a2) */
    wr16(m, a2 + 0xB2u, 0u);                                           /* 0x01D72E clr.w $b2(a2) */
    push_long(m, r, 0x01D736u);                                        /* 0x01D732 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr8(m, r->a[3], (uint8_t)(rd8(m, r->a[3]) | 0x04u));               /* 0x01D736 bset.b #$2, $0(a3) */
    wr8(m, r->a[3], (uint8_t)(rd8(m, r->a[3]) | 0x01u));               /* 0x01D73C bset.b #$0, $0(a3) */
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) | 0x04u));         /* 0x01D742 bset.b #$2, $2(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xF7u));         /* 0x01D748 bclr.b #$3, $3(a2) */
    wr32(m, r->a[3] + 0x04u, rd32(m, a2 + 0x04u));                     /* 0x01D74E move.l $4(a2), $4(a3) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01D754 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01D758 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01D75C clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01D760 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01D764 clr.w $62(a2) */
    wr16(m, a2 + 0x1Eu, 0u);                                           /* 0x01D768 clr.w $1e(a2) */
    r->d[7] = 0x0u;                                                    /* 0x01D76C moveq #$0, d7 */
L_01D76E:
    if (rd16(m, a2 + 0x5Eu) == 0u) goto L_01D788;                      /* 0x01D76E..0x01D772 tst.w $5e(a2) ; beq.b $1d788 */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFEu));         /* 0x01D774 bclr.b #$0, $3(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01D77A clr.w $5e(a2) */
    push_long(m, r, 0x01D782u);                                        /* 0x01D77E jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    r->a[0] = rd32(m, a2 + 0x78u);                                     /* 0x01D782 movea.l $78(a2), a0 */
    r->pc = r->a[0];                                                   /* 0x01D786 jmp (a0) */
    return 0;
L_01D788:
    if (rd16(m, a2 + 0x40u) != 0u) goto L_01D7D0;                      /* 0x01D788..0x01D78C tst.w $40(a2) ; bne.b $1d7d0 */
    if (rd8(m, r->a[4] + 0x06u) != 0x03u) goto L_01D7EA;               /* 0x01D78E..0x01D794 cmpi.b #$3, $6(a4) ; bne.w $1d7ea */
    wr32(m, a2 + 0x3Cu, 0x30000u);                                     /* 0x01D798 move.l #$30000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFD000u);                                  /* 0x01D7A0 move.l #$ffffd000, $40(a2) */
    if (play_sound(m, r, 0x74u, 0x01D7B6u) < 0) return -1;             /* 0x01D7A8..0x01D7B6 jsr $7c16.l, sound 0x74 */
    if (play_sound(m, r, 0xAEu, 0x01D7C8u) < 0) return -1;             /* 0x01D7BA..0x01D7C8 jsr $7c16.l, sound 0xAE */
    goto L_01D856;                                                     /* 0x01D7CC bra.w $1d856 */
L_01D7D0:
    if ((int32_t)rd32(m, a2 + 0x08u) > 0) goto L_01D7EA;               /* 0x01D7D0..0x01D7D4 tst.l $8(a2) ; bgt.b $1d7ea */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01D7D6 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01D7DA clr.l $40(a2) */
    r->a[4] += 0x10u;                                                  /* 0x01D7DE lea.l $10(a4), a4 */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01D7E2..0x01D7E6 clr.w $62(a2) ; bra.w $1d910 */
    goto L_01D910;
L_01D7EA:
    if ((uint16_t)r->d[7] != 0u) goto L_01D8AE;                        /* 0x01D7EA..0x01D7EC tst.w d7 ; bne.w $1d8ae */
    if (rd8(m, r->a[4] + 0x06u) != 0x01u) goto L_01D856;               /* 0x01D7F0..0x01D7F6 cmpi.b #$1, $6(a4) ; bne.b $1d856 */
    r->a[0] = r->a[4];                                                 /* 0x01D7F8 movea.l a4, a0 */
    push_long(m, r, r->a[1]);                                          /* 0x01D7FA movem.l a1, -(a7) */
    r->a[1] = rd32(m, a2 + 0x6Cu);                                     /* 0x01D7FE movea.l $6c(a2), a1 */
    push_long(m, r, 0x01D808u);                                        /* 0x01D802 jsr $3cf3e.l */
    if (Kk_03CF3E(m, r) < 0) return -1;
    a2 = r->a[2]; /* the callee leaves A2 = +0x6C of the victim (normally this fighter) */
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x01D808 movem.l (a7)+, a1 */
    r->a[7] += 4u;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x04u));             /* 0x01D80C move.w $4(a1), d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_01D81A;             /* 0x01D810..0x01D816 btst.b #$0, $c(a2) ; bne.b $1d81a */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x01D818 neg.w d0 */
L_01D81A:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x04u))); /* 0x01D81A add.w $4(a2), d0 */
    wr16(m, r->a[3] + 0x04u, (uint16_t)r->d[0]);                       /* 0x01D81E move.w d0, $4(a3) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x08u));                  /* 0x01D822 move.w $8(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[1] + 0x06u))); /* 0x01D826 add.w $6(a1), d0 */
    wr16(m, r->a[3] + 0x08u, (uint16_t)r->d[0]);                       /* 0x01D82A move.w d0, $8(a3) */
    r->d[0] = set_word(r->d[0], 0x0032u);                              /* 0x01D82E move.w #$32, d0 */
    push_long(m, r, 0x01D836u);                                        /* 0x01D832 jsr $7c68.w */
    if (add_damage(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x003Cu);                              /* 0x01D836 move.w #$3c, d0 */
    push_long(m, r, 0x01D83Eu);                                        /* 0x01D83A jsr $7c6e.w */
    if (Kk_007C6E(m, r) < 0) return -1;
    push_long(m, r, r->a[3]);                                          /* 0x01D83E move.l a3, -(a7) */
    push_word(m, r, rd16(m, r->a[3] + 0x14u));                         /* 0x01D840 move.w $14(a3), -(a7) */
    push_long(m, r, 0x01D848u);                                        /* 0x01D844 jsr $c34.w */
    if (restart_task(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x01D848 addq.l #$6, a7 */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x01D84A move.w $20(a2), $1e(a2) */
    r->d[7] = 0xFFFFFFFFu;                                             /* 0x01D850 moveq #$ff, d7 */
    wr8(m, r->a[5] + 0x3C25u, 0xFFu);                                  /* 0x01D852 st.b $3c25(a5) */
L_01D856:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x01D856 move.w $0(a4), d0 */
    if ((uint16_t)r->d[0] != rd16(m, a2 + 0x62u)) goto L_01D864;       /* 0x01D85A..0x01D85E cmp.w $62(a2), d0 ; bne.b $1d864 */
    r->a[1] += 0x0Cu;                                                  /* 0x01D860 lea.l $c(a1), a1 */
L_01D864:
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x01D864 movea.l $aa(a2), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x615Eu));           /* 0x01D868 move.w $615e(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00A0u)); /* 0x01D86C addi.w #$a0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x04u))); /* 0x01D870 sub.w $4(a2), d0 */
    if ((int16_t)(uint16_t)r->d[0] > 0x40) goto L_01D88A;              /* 0x01D874..0x01D878 cmpi.w #$40, d0 ; bgt.b $1d88a */
    if ((int16_t)(uint16_t)r->d[0] >= -0x40) goto L_01D8A0;            /* 0x01D87A..0x01D87E cmpi.w #$ffc0, d0 ; bge.b $1d8a0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_01D892;             /* 0x01D880..0x01D886 btst.b #$0, $c(a2) ; bne.b $1d892 */
    goto L_01D89A;                                                     /* 0x01D888 bra.b $1d89a */
L_01D88A:
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_01D89A;             /* 0x01D88A..0x01D890 btst.b #$0, $c(a2) ; bne.b $1d89a */
L_01D892:
    wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x08u));                     /* 0x01D892..0x01D898 move.w $8(a1), $1c(a2) ; bra.b $1d8a0 */
    goto L_01D8A0;
L_01D89A:
    wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x0Au));                     /* 0x01D89A move.w $a(a1), $1c(a2) */
L_01D8A0:
    push_long(m, r, 0x01D8A4u);                                        /* 0x01D8A0 jsr $75f8.w */
    if (Kk_0075F8(m, r) < 0) return -1;
    if ((uint16_t)r->d[7] == 0u) goto L_01D8AE;                        /* 0x01D8A4..0x01D8A6 tst.w d7 ; beq.b $1d8ae */
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                          /* 0x01D8A8 move.w $bc(a2), $1c(a2) */
L_01D8AE:
    if ((rd8(m, a2 + 0x03u) & 0x01u) != 0u) goto L_01D910;             /* 0x01D8AE..0x01D8B4 btst.b #$0, $3(a2) ; bne.b $1d910 */
    if (rd8(m, r->a[4] + 0x06u) != 0x02u) goto L_01D910;               /* 0x01D8B6..0x01D8BC cmpi.b #$2, $6(a4) ; bne.b $1d910 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x14u));                  /* 0x01D8BE move.w $14(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0006u)); /* 0x01D8C2 subq.w #$6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] ^ 0x0001u)); /* 0x01D8C4 eori.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 2));   /* 0x01D8C8 lsl.w #$2, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0002u)); /* 0x01D8CA addq.w #$2, d0 */
    r->d[2] = set_word(r->d[2], rd16(m, a2 + 0xB0u));                  /* 0x01D8CC move.w $b0(a2), d2 */
    if ((uint16_t)r->d[2] != 0u) goto L_01D8D6;                        /* 0x01D8D0 bne.b $1d8d6 */
    r->d[2] = set_word(r->d[2], rd16(m, a2 + 0xAEu));                  /* 0x01D8D2 move.w $ae(a2), d2 */
L_01D8D6:
    r->d[3] = set_word(r->d[3], rd16(m, a2 + 0xB2u));                  /* 0x01D8D6 move.w $b2(a2), d3 */
    push_long(m, r, r->a[1]);                                          /* 0x01D8DA movem.l a1, -(a7) */
    push_long(m, r, 0x01D8E4u);                                        /* 0x01D8DE jsr $3d3ee.l */
    if (Kk_03D3EE(m, r) < 0) return -1;
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x01D8E4 movem.l (a7)+, a1 */
    r->a[7] += 4u;
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x01u));         /* 0x01D8E8 bset.b #$0, $3(a2) */
    if ((int8_t)rd8(m, r->a[4] + 0x06u) >= 0x3) goto L_01D910;         /* 0x01D8EE..0x01D8F4 cmpi.b #$3, $6(a4) ; bge.b $1d910 */
    wr16(m, r->a[5] + 0x6166u, 0x0010u);                               /* 0x01D8F6 move.w #$10, $6166(a5) */
    r->d[0] = 0x0u;                                                    /* 0x01D8FC moveq #$0, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a2 + 0xAEu));                  /* 0x01D8FE move.w $ae(a2), d1 */
    push_long(m, r, r->a[1]);                                          /* 0x01D902 movem.l a1, -(a7) */
    push_long(m, r, 0x01D90Cu);                                        /* 0x01D906 jsr $4d7d6.l */
    if (spark(m, r) < 0) return -1;
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x01D90C movem.l (a7)+, a1 */
    r->a[7] += 4u;
L_01D910:
    push_long(m, r, r->a[3]);                                          /* 0x01D910 movem.l d6/a1/a3, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x01D918u);                                        /* 0x01D914 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01D918:
    r->d[6] = rd32(m, r->a[7]);                                        /* 0x01D918 movem.l (a7)+, d6/a1/a3 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_01D76E;                   /* 0x01D91C..0x01D920 cmpi.w #$ffff, d7 ; bne.w $1d76e */
    r->d[7] = 0xFFFFFFFEu;                                             /* 0x01D924 moveq #$fe, d7 */
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) & 0xFBu));         /* 0x01D926..0x01D92C bclr.b #$2, $2(a2) ; bra.w $1d76e */
    goto L_01D76E;
L_01D930:
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x08u));         /* 0x01D930 bset.b #$3, $3(a2) */
    wr16(m, r->a[3] + 0x0Cu, rd16(m, a2 + 0x0Cu));                     /* 0x01D936 move.w $c(a2), $c(a3) */
    wr16(m, r->a[3] + 0x0Cu, (uint16_t)(rd16(m, r->a[3] + 0x0Cu) ^ 0x0100u)); /* 0x01D93C eori.w #$100, $c(a3) */
    wr16(m, r->a[3] + 0x1Au, 0x0023u);                                 /* 0x01D942 move.w #$23, $1a(a3) */
    wr16(m, a2 + 0x5Au, 0x004Cu);                                      /* 0x01D948 move.w #$4c, $5a(a2) */
    wr16(m, r->a[3] + 0x5Au, 0u);                                      /* 0x01D94E clr.w $5a(a3) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01D952 move.w #$b, $10(a2) */
    wr16(m, r->a[3] + 0x10u, 0x000Au);                                 /* 0x01D958 move.w #$a, $10(a3) */
    wr16(m, a2 + 0xB0u, 0u);                                           /* 0x01D95E clr.w $b0(a2) */
    wr16(m, a2 + 0xB2u, 0u);                                           /* 0x01D962 clr.w $b2(a2) */
    wr32(m, a2 + 0xB8u, 0x1D972u);                                     /* 0x01D966..0x01D96E move.l #$1d972, $b8(a2) ; jmp $5d7a.w */
    r->pc = 0x005D7Au; return 0;
}
