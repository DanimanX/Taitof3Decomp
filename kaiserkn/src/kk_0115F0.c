/* ROM 0x0115F0: run the paired fighter animation for move 0x59, ending at the jump state. */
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

int Kk_0115F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x0117D6u: goto L_0117D6;
    case 0x0117DEu: goto L_0117DE;
    default: goto L_0115F0;
    }
L_0115F0:
    wr16(m, a2 + 0x5Au, 0x0059u);                                      /* 0x0115F0 move.w #$59, $5a(a2) */
    push_long(m, r, 0x0115FAu);                                        /* 0x0115F6 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    push_long(m, r, r->d[0]);                                          /* 0x0115FA movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x14u));             /* 0x0115FE move.w $14(a3), d0 */
    push_long(m, r, 0x011608u);                                        /* 0x011602 jsr $7c2e.l */
    if (Kk_007C2E(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x011608 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    if (play_sound(m, r, 0x3Au, 0x01161Au) < 0) return -1;             /* 0x01160C..0x01161A jsr $7c16.l, sound 0x3A */
    wr8(m, r->a[3], (uint8_t)(rd8(m, r->a[3]) | 0x04u));               /* 0x01161E bset.b #$2, $0(a3) */
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) | 0x04u));         /* 0x011624 bset.b #$2, $2(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x01162A bclr.b #$2, $3(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFEu));         /* 0x011630 bclr.b #$0, $3(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x08u));         /* 0x011636 bset.b #$3, $3(a2) */
    wr32(m, r->a[3] + 0x04u, rd32(m, a2 + 0x04u));                     /* 0x01163C move.l $4(a2), $4(a3) */
    wr32(m, a2 + 0x08u, (uint32_t)(rd32(m, a2 + 0x08u) + 0x300000u));  /* 0x011642 addi.l #$300000, $8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01164A clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01164E clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x011652 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFF8000u);                                  /* 0x011656 move.l #$ffff8000, $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01165E clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x011662 move.w #$b, $10(a2) */
    wr16(m, r->a[3] + 0x10u, 0x000Au);                                 /* 0x011668 move.w #$a, $10(a3) */
    wr16(m, a2 + 0x1Eu, 0u);                                           /* 0x01166E clr.w $1e(a2) */
    r->d[7] = 0x0u;                                                    /* 0x011672 moveq #$0, d7 */
L_011674:
    if (rd16(m, a2 + 0x5Eu) == 0u) goto L_011688;                      /* 0x011674..0x011678 tst.w $5e(a2) ; beq.b $11688 */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFEu));         /* 0x01167A bclr.b #$0, $3(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x011680..0x011684 clr.w $5e(a2) ; jmp $5d4a.w */
    r->pc = 0x005D4Au; return 0;
L_011688:
    if (rd32(m, a2 + 0x40u) == 0u) goto L_0116C4;                      /* 0x011688..0x01168C tst.l $40(a2) ; beq.b $116c4 */
    if ((int32_t)rd32(m, a2 + 0x08u) > 0) goto L_011734;               /* 0x01168E..0x011692 tst.l $8(a2) ; bgt.w $11734 */
    if (play_sound(m, r, 0xB4u, 0x0116A4u) < 0) return -1;             /* 0x011696..0x0116A4 jsr $7c16.l, sound 0xB4 */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x0116A8 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x0116AC clr.l $40(a2) */
    r->d[0] = 0x6u;                                                    /* 0x0116B0 moveq #$6, d0 */
    push_long(m, r, 0x0116B6u);                                        /* 0x0116B2 jsr $7b64.w */
    if (sKk_007B64(m, r) < 0) return -1;
    wr16(m, a2 + 0x5Au, 0x005Au);                                      /* 0x0116B6 move.w #$5a, $5a(a2) */
    push_long(m, r, 0x0116C0u);                                        /* 0x0116BC jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x0116C0 clr.w $62(a2) */
L_0116C4:
    if ((uint16_t)r->d[7] != 0u) goto L_0117D6;                        /* 0x0116C4..0x0116C6 tst.w d7 ; bne.w $117d6 */
    if (rd8(m, r->a[4] + 0x06u) != 0x01u) goto L_011734;               /* 0x0116CA..0x0116D0 cmpi.b #$1, $6(a4) ; bne.b $11734 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x04u));             /* 0x0116D2 move.w $4(a1), d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_0116E0;             /* 0x0116D6..0x0116DC btst.b #$0, $c(a2) ; beq.b $116e0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x0116DE neg.w d0 */
L_0116E0:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x04u))); /* 0x0116E0 add.w $4(a2), d0 */
    wr16(m, r->a[3] + 0x04u, (uint16_t)r->d[0]);                       /* 0x0116E4 move.w d0, $4(a3) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x08u));                  /* 0x0116E8 move.w $8(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[1] + 0x06u))); /* 0x0116EC add.w $6(a1), d0 */
    wr16(m, r->a[3] + 0x08u, (uint16_t)r->d[0]);                       /* 0x0116F0 move.w d0, $8(a3) */
    wr16(m, r->a[3] + 0x1Au, 0x0023u);                                 /* 0x0116F4 move.w #$23, $1a(a3) */
    wr16(m, r->a[3] + 0x0Cu, rd16(m, a2 + 0x0Cu));                     /* 0x0116FA move.w $c(a2), $c(a3) */
    wr16(m, r->a[3] + 0x84u, rd16(m, r->a[3] + 0x0Cu));                /* 0x011700 move.w $c(a3), $84(a3) */
    wr16(m, r->a[3] + 0x84u, (uint16_t)(rd16(m, r->a[3] + 0x84u) ^ 0x0100u)); /* 0x011706 eori.w #$100, $84(a3) */
    r->d[0] = set_word(r->d[0], 0x003Cu);                              /* 0x01170C move.w #$3c, d0 */
    push_long(m, r, 0x011714u);                                        /* 0x011710 jsr $7c68.w */
    if (add_damage(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x003Cu);                              /* 0x011714 move.w #$3c, d0 */
    push_long(m, r, 0x01171Cu);                                        /* 0x011718 jsr $7c6e.w */
    if (Kk_007C6E(m, r) < 0) return -1;
    push_long(m, r, r->a[3]);                                          /* 0x01171C move.l a3, -(a7) */
    push_word(m, r, rd16(m, r->a[3] + 0x14u));                         /* 0x01171E move.w $14(a3), -(a7) */
    push_long(m, r, 0x011726u);                                        /* 0x011722 jsr $c34.w */
    if (restart_task(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x011726 addq.l #$6, a7 */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x011728 move.w $20(a2), $1e(a2) */
    r->d[7] = 0xFFFFFFFFu;                                             /* 0x01172E moveq #$ff, d7 */
    wr8(m, r->a[5] + 0x3C25u, 0xFFu);                                  /* 0x011730 st.b $3c25(a5) */
L_011734:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x011734 move.w $0(a4), d0 */
    if ((uint16_t)r->d[0] != rd16(m, a2 + 0x62u)) goto L_01174A;       /* 0x011738..0x01173C cmp.w $62(a2), d0 ; bne.b $1174a */
    r->a[1] += 0x0Cu;                                                  /* 0x01173E lea.l $c(a1), a1 */
    if ((int16_t)rd16(m, r->a[1]) >= 0) goto L_01174A;                 /* 0x011742..0x011744 tst.w (a1) ; bpl.b $1174a */
    r->a[1] = rd32(m, r->a[1] + 0x02u);                                /* 0x011746 movea.l $2(a1), a1 */
L_01174A:
    wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x08u));                     /* 0x01174A move.w $8(a1), $1c(a2) */
    wr16(m, r->a[3] + 0x10u, rd16(m, r->a[1] + 0x0Au));                /* 0x011750 move.w $a(a1), $10(a3) */
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x011756 movea.l $aa(a2), a0 */
    push_long(m, r, 0x01175Eu);                                        /* 0x01175A jsr $75f8.w */
    if (Kk_0075F8(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x03u) & 0x01u) != 0u) goto L_0117D6;             /* 0x01175E..0x011764 btst.b #$0, $3(a2) ; bne.b $117d6 */
    if (rd8(m, r->a[4] + 0x06u) != 0x02u) goto L_0117D6;               /* 0x011766..0x01176C cmpi.b #$2, $6(a4) ; bne.b $117d6 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x0Cu);            /* 0x01176E move.b $c(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0001u)); /* 0x011772 andi.w #$1, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x011776 swap d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x14u));             /* 0x011778 move.w $14(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0006u)); /* 0x01177C subq.w #$6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x000Eu)); /* 0x01177E addi.w #$e, d0 */
    r->d[2] = set_word(r->d[2], rd16(m, a2 + 0xAEu));                  /* 0x011782 move.w $ae(a2), d2 */
    r->d[3] = 0x0u;                                                    /* 0x011786 moveq #$0, d3 */
    push_long(m, r, r->a[1]);                                          /* 0x011788 movem.l a1, -(a7) */
    push_long(m, r, 0x011792u);                                        /* 0x01178C jsr $3d3ee.l */
    if (Kk_03D3EE(m, r) < 0) return -1;
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x011792 movem.l (a7)+, a1 */
    r->a[7] += 4u;
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x01u));         /* 0x011796 bset.b #$0, $3(a2) */
    wr16(m, r->a[5] + 0x6166u, 0x0020u);                               /* 0x01179C move.w #$20, $6166(a5) */
    r->d[0] = 0x0u;                                                    /* 0x0117A2 moveq #$0, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a2 + 0xAEu));                  /* 0x0117A4 move.w $ae(a2), d1 */
    push_long(m, r, r->a[1]);                                          /* 0x0117A8 movem.l a1, -(a7) */
    push_long(m, r, 0x0117B2u);                                        /* 0x0117AC jsr $4d7d6.l */
    if (spark(m, r) < 0) return -1;
    r->a[0] = r->a[4];                                                 /* 0x0117B2 movea.l a4, a0 */
    r->a[1] = rd32(m, a2 + 0x6Cu);                                     /* 0x0117B4 movea.l $6c(a2), a1 */
    push_long(m, r, 0x0117BEu);                                        /* 0x0117B8 jsr $3cf3e.l */
    if (Kk_03CF3E(m, r) < 0) return -1;
    a2 = r->a[2]; /* the callee leaves A2 = +0x6C of the victim (normally this fighter) */
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x0117BE movem.l (a7)+, a1 */
    r->a[7] += 4u;
    push_long(m, r, 0x0117C6u);                                        /* 0x0117C2 jsr $7bc2.w */
    if (Kk_007BC2(m, r) < 0) return -1;
    if ((int16_t)rd16(m, r->a[3] + 0x60u) >= 0) goto L_0117D6;         /* 0x0117C6..0x0117CA tst.w $60(a3) ; bpl.b $117d6 */
    wr16(m, a2 + 0x64u, 0x001Eu);                                      /* 0x0117CC move.w #$1e, $64(a2) */
    wr8(m, r->a[5] + 0x139Au, 0xFFu);                                  /* 0x0117D2 st.b $139a(a5) */
L_0117D6:
    push_long(m, r, r->a[3]);                                          /* 0x0117D6 movem.l d6/a1/a3, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x0117DEu);                                        /* 0x0117DA jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_0117DE:
    r->d[6] = rd32(m, r->a[7]);                                        /* 0x0117DE movem.l (a7)+, d6/a1/a3 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_011674;                   /* 0x0117E2..0x0117E6 cmpi.w #$ffff, d7 ; bne.w $11674 */
    r->d[7] = 0xFFFFFFFEu;                                             /* 0x0117EA moveq #$fe, d7 */
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) & 0xFBu));         /* 0x0117EC bclr.b #$2, $2(a2) */
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                          /* 0x0117F2..0x0117F8 move.w $bc(a2), $1c(a2) ; bra.w $11674 */
    goto L_011674;
}
