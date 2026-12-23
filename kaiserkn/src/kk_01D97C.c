/* ROM 0x01D97C: parts of a fighter move, entered by branches of its neighbours. */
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

int Kk_01D97C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01DC54u: goto L_01DC54;
    default: goto L_01D97C;
    }
L_01D97C:
    push_long(m, r, r->d[0]);                                          /* 0x01D97C movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x14u));             /* 0x01D980 move.w $14(a3), d0 */
    push_long(m, r, 0x01D98Au);                                        /* 0x01D984 jsr $7c2e.l */
    if (Kk_007C2E(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x01D98A movem.l (a7)+, d0 */
    r->a[7] += 4u;
    wr16(m, r->a[3] + 0x0Cu, rd16(m, a2 + 0x0Cu));                     /* 0x01D98E move.w $c(a2), $c(a3) */
    wr16(m, r->a[3] + 0x84u, (uint16_t)(rd16(m, r->a[3] + 0x84u) ^ 0x0100u)); /* 0x01D994 eori.w #$100, $84(a3) */
    wr16(m, a2 + 0x5Au, 0x004Bu);                                      /* 0x01D99A move.w #$4b, $5a(a2) */
    wr16(m, r->a[3] + 0x5Au, 0u);                                      /* 0x01D9A0 clr.w $5a(a3) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01D9A4 move.w #$b, $10(a2) */
    wr16(m, r->a[3] + 0x10u, 0x000Au);                                 /* 0x01D9AA move.w #$a, $10(a3) */
    wr16(m, a2 + 0xB0u, 0x0001u);                                      /* 0x01D9B0 move.w #$1, $b0(a2) */
    wr16(m, a2 + 0xB2u, 0x0040u);                                      /* 0x01D9B6 move.w #$40, $b2(a2) */
    push_long(m, r, 0x01D9C0u);                                        /* 0x01D9BC jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr8(m, r->a[3], (uint8_t)(rd8(m, r->a[3]) | 0x04u));               /* 0x01D9C0 bset.b #$2, $0(a3) */
    wr8(m, r->a[3], (uint8_t)(rd8(m, r->a[3]) | 0x01u));               /* 0x01D9C6 bset.b #$0, $0(a3) */
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) | 0x04u));         /* 0x01D9CC bset.b #$2, $2(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xF7u));         /* 0x01D9D2 bclr.b #$3, $3(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01D9D8 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01D9DC clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01D9E0 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01D9E4 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01D9E8 clr.w $62(a2) */
    wr16(m, a2 + 0x1Eu, 0u);                                           /* 0x01D9EC clr.w $1e(a2) */
    r->d[6] = 0x0u;                                                    /* 0x01D9F0 moveq #$0, d6 */
    r->d[7] = 0x0u;                                                    /* 0x01D9F2 moveq #$0, d7 */
L_01D9F4:
    if (rd16(m, a2 + 0x5Eu) == 0u) goto L_01DA0A;                      /* 0x01D9F4..0x01D9F8 tst.w $5e(a2) ; beq.b $1da0a */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFEu));         /* 0x01D9FA bclr.b #$0, $3(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01DA00 clr.w $5e(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                                     /* 0x01DA04 movea.l $78(a2), a0 */
    r->pc = r->a[0];                                                   /* 0x01DA08 jmp (a0) */
    return 0;
L_01DA0A:
    if (rd16(m, a2 + 0x40u) != 0u) goto L_01DA9A;                      /* 0x01DA0A..0x01DA0E tst.w $40(a2) ; bne.w $1da9a */
    if (rd16(m, a2 + 0x5Au) != 0x004Bu) goto L_01DA34;                 /* 0x01DA12..0x01DA18 cmpi.w #$4b, $5a(a2) ; bne.b $1da34 */
    if (rd16(m, a2 + 0x62u) != 0x000Du) goto L_01DA34;                 /* 0x01DA1A..0x01DA20 cmpi.w #$d, $62(a2) ; bne.b $1da34 */
    if (play_sound(m, r, 0x76u, 0x01DA30u) < 0) return -1;             /* 0x01DA22..0x01DA30 jsr $7c16.l, sound 0x76 */
L_01DA34:
    if (rd8(m, r->a[4] + 0x06u) != 0x03u) goto L_01DAE2;               /* 0x01DA34..0x01DA3A cmpi.b #$3, $6(a4) ; bne.w $1dae2 */
    wr32(m, a2 + 0x3Cu, 0x140000u);                                    /* 0x01DA3E move.l #$140000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFF8000u);                                  /* 0x01DA46 move.l #$ffff8000, $40(a2) */
    if (play_sound(m, r, 0xAEu, 0x01DA5Cu) < 0) return -1;             /* 0x01DA4E..0x01DA5C jsr $7c16.l, sound 0xAE */
    r->d[0] = 0x10000u;                                                /* 0x01DA60 move.l #$10000, d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_01DA80;             /* 0x01DA66..0x01DA6C btst.b #$0, $c(a2) ; beq.b $1da80 */
    r->d[1] = set_word(r->d[1], rd16(m, a2 + 0x04u));                  /* 0x01DA6E move.w $4(a2), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - rd16(m, r->a[5] + 0x6156u))); /* 0x01DA72 sub.w $6156(a5), d1 */
    if ((int16_t)(uint16_t)r->d[1] <= 0xA0) goto L_01DA92;             /* 0x01DA76..0x01DA7A cmpi.w #$a0, d1 ; ble.b $1da92 */
L_01DA7C:
    r->d[0] = 0u - r->d[0];                                            /* 0x01DA7C..0x01DA7E neg.l d0 ; bra.b $1da92 */
    goto L_01DA92;
L_01DA80:
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x6158u));           /* 0x01DA80 move.w $6158(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0140u)); /* 0x01DA84 addi.w #$140, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - rd16(m, a2 + 0x04u))); /* 0x01DA88 sub.w $4(a2), d1 */
    if ((int16_t)(uint16_t)r->d[1] <= 0xA0) goto L_01DA7C;             /* 0x01DA8C..0x01DA90 cmpi.w #$a0, d1 ; ble.b $1da7c */
L_01DA92:
    wr32(m, a2 + 0x34u, r->d[0]);                                      /* 0x01DA92..0x01DA96 move.l d0, $34(a2) ; bra.w $1db40 */
    goto L_01DB40;
L_01DA9A:
    if (rd16(m, a2 + 0x62u) != 0x0001u) goto L_01DAB4;                 /* 0x01DA9A..0x01DAA0 cmpi.w #$1, $62(a2) ; bne.b $1dab4 */
    if (play_sound(m, r, 0xADu, 0x01DAB0u) < 0) return -1;             /* 0x01DAA2..0x01DAB0 jsr $7c16.l, sound 0xAD */
L_01DAB4:
    if ((int32_t)rd32(m, a2 + 0x08u) > 0) goto L_01DB40;               /* 0x01DAB4..0x01DAB8 tst.l $8(a2) ; bgt.w $1db40 */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01DABC clr.l $34(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01DAC0 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01DAC4 clr.l $40(a2) */
    wr16(m, a2 + 0x5Au, 0x004Eu);                                      /* 0x01DAC8 move.w #$4e, $5a(a2) */
    push_long(m, r, 0x01DAD2u);                                        /* 0x01DACE jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x0026u);                              /* 0x01DAD2 move.w #$26, d0 */
    push_long(m, r, 0x01DADAu);                                        /* 0x01DAD6 jsr $7b64.w */
    if (sKk_007B64(m, r) < 0) return -1;
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01DADA..0x01DADE clr.w $62(a2) ; bra.w $1dc4c */
    goto L_01DC4C;
L_01DAE2:
    if ((uint16_t)r->d[7] != 0u) goto L_01DBBE;                        /* 0x01DAE2..0x01DAE4 tst.w d7 ; bne.w $1dbbe */
    if (rd8(m, r->a[4] + 0x06u) != 0x01u) goto L_01DB40;               /* 0x01DAE8..0x01DAEE cmpi.b #$1, $6(a4) ; bne.b $1db40 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x04u));             /* 0x01DAF0 move.w $4(a1), d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_01DAFE;             /* 0x01DAF4..0x01DAFA btst.b #$0, $c(a2) ; bne.b $1dafe */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x01DAFC neg.w d0 */
L_01DAFE:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x04u))); /* 0x01DAFE add.w $4(a2), d0 */
    wr16(m, r->a[3] + 0x04u, (uint16_t)r->d[0]);                       /* 0x01DB02 move.w d0, $4(a3) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x08u));                  /* 0x01DB06 move.w $8(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[1] + 0x06u))); /* 0x01DB0A add.w $6(a1), d0 */
    wr16(m, r->a[3] + 0x08u, (uint16_t)r->d[0]);                       /* 0x01DB0E move.w d0, $8(a3) */
    wr16(m, r->a[3] + 0x1Au, 0x0024u);                                 /* 0x01DB12 move.w #$24, $1a(a3) */
    r->d[0] = set_word(r->d[0], 0x0032u);                              /* 0x01DB18 move.w #$32, d0 */
    push_long(m, r, 0x01DB20u);                                        /* 0x01DB1C jsr $7c68.w */
    if (add_damage(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x003Cu);                              /* 0x01DB20 move.w #$3c, d0 */
    push_long(m, r, 0x01DB28u);                                        /* 0x01DB24 jsr $7c6e.w */
    if (Kk_007C6E(m, r) < 0) return -1;
    push_long(m, r, r->a[3]);                                          /* 0x01DB28 move.l a3, -(a7) */
    push_word(m, r, rd16(m, r->a[3] + 0x14u));                         /* 0x01DB2A move.w $14(a3), -(a7) */
    push_long(m, r, 0x01DB32u);                                        /* 0x01DB2E jsr $c34.w */
    if (restart_task(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x01DB32 addq.l #$6, a7 */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x01DB34 move.w $20(a2), $1e(a2) */
    r->d[7] = 0xFFFFFFFFu;                                             /* 0x01DB3A moveq #$ff, d7 */
    wr8(m, r->a[5] + 0x3C25u, 0xFFu);                                  /* 0x01DB3C st.b $3c25(a5) */
L_01DB40:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x01DB40 move.w $0(a4), d0 */
    if ((uint16_t)r->d[0] != rd16(m, a2 + 0x62u)) goto L_01DB74;       /* 0x01DB44..0x01DB48 cmp.w $62(a2), d0 ; bne.b $1db74 */
    r->a[1] += 0x0Cu;                                                  /* 0x01DB4A lea.l $c(a1), a1 */
    if ((int16_t)rd16(m, r->a[1]) >= 0) goto L_01DB56;                 /* 0x01DB4E..0x01DB50 tst.w (a1) ; bpl.b $1db56 */
    r->a[1] = rd32(m, r->a[1] + 0x02u);                                /* 0x01DB52 movea.l $2(a1), a1 */
L_01DB56:
    if ((uint16_t)r->d[6] != 0u) goto L_01DB74;                        /* 0x01DB56..0x01DB58 tst.w d6 ; bne.b $1db74 */
    wr32(m, a2 + 0x04u, rd32(m, r->a[3] + 0x04u));                     /* 0x01DB5A move.l $4(a3), $4(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x04u));             /* 0x01DB60 move.w $4(a1), d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_01DB6E;             /* 0x01DB64..0x01DB6A btst.b #$0, $c(a2) ; beq.b $1db6e */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x01DB6C neg.w d0 */
L_01DB6E:
    wr16(m, a2 + 0x04u, (uint16_t)(rd16(m, a2 + 0x04u) + (uint16_t)r->d[0])); /* 0x01DB6E add.w d0, $4(a2) */
    r->d[6] = 0xFFFFFFFFu;                                             /* 0x01DB72 moveq #$ff, d6 */
L_01DB74:
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x01DB74 movea.l $aa(a2), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x615Eu));           /* 0x01DB78 move.w $615e(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00A0u)); /* 0x01DB7C addi.w #$a0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x04u))); /* 0x01DB80 sub.w $4(a2), d0 */
    if ((int16_t)(uint16_t)r->d[0] > 0x40) goto L_01DB9A;              /* 0x01DB84..0x01DB88 cmpi.w #$40, d0 ; bgt.b $1db9a */
    if ((int16_t)(uint16_t)r->d[0] >= -0x40) goto L_01DBB0;            /* 0x01DB8A..0x01DB8E cmpi.w #$ffc0, d0 ; bge.b $1dbb0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_01DBA2;             /* 0x01DB90..0x01DB96 btst.b #$0, $c(a2) ; bne.b $1dba2 */
    goto L_01DBAA;                                                     /* 0x01DB98 bra.b $1dbaa */
L_01DB9A:
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_01DBAA;             /* 0x01DB9A..0x01DBA0 btst.b #$0, $c(a2) ; bne.b $1dbaa */
L_01DBA2:
    wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x08u));                     /* 0x01DBA2..0x01DBA8 move.w $8(a1), $1c(a2) ; bra.b $1dbb0 */
    goto L_01DBB0;
L_01DBAA:
    wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x0Au));                     /* 0x01DBAA move.w $a(a1), $1c(a2) */
L_01DBB0:
    push_long(m, r, 0x01DBB4u);                                        /* 0x01DBB0 jsr $75f8.w */
    if (Kk_0075F8(m, r) < 0) return -1;
    if ((uint16_t)r->d[7] == 0u) goto L_01DBBE;                        /* 0x01DBB4..0x01DBB6 tst.w d7 ; beq.b $1dbbe */
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                          /* 0x01DBB8 move.w $bc(a2), $1c(a2) */
L_01DBBE:
    if ((rd8(m, a2 + 0x03u) & 0x01u) != 0u) goto L_01DC4C;             /* 0x01DBBE..0x01DBC4 btst.b #$0, $3(a2) ; bne.w $1dc4c */
    if (rd8(m, r->a[4] + 0x06u) != 0x02u) goto L_01DC4C;               /* 0x01DBC8..0x01DBCE cmpi.b #$2, $6(a4) ; bne.w $1dc4c */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x14u));                  /* 0x01DBD2 move.w $14(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0006u)); /* 0x01DBD6 subq.w #$6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] ^ 0x0001u)); /* 0x01DBD8 eori.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 2));   /* 0x01DBDC lsl.w #$2, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0003u)); /* 0x01DBDE addq.w #$3, d0 */
    r->d[2] = set_word(r->d[2], rd16(m, a2 + 0x04u));                  /* 0x01DBE0 move.w $4(a2), d2 */
    r->d[3] = set_word(r->d[3], 0x0040u);                              /* 0x01DBE4 move.w #$40, d3 */
    push_long(m, r, r->a[1]);                                          /* 0x01DBE8 movem.l a1, -(a7) */
    push_long(m, r, 0x01DBF2u);                                        /* 0x01DBEC jsr $3d3ee.l */
    if (Kk_03D3EE(m, r) < 0) return -1;
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x01DBF2 movem.l (a7)+, a1 */
    r->a[7] += 4u;
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x01u));         /* 0x01DBF6 bset.b #$0, $3(a2) */
    if ((int8_t)rd8(m, r->a[4] + 0x06u) >= 0x3) goto L_01DC4C;         /* 0x01DBFC..0x01DC02 cmpi.b #$3, $6(a4) ; bge.b $1dc4c */
    wr16(m, r->a[5] + 0x6166u, 0x0010u);                               /* 0x01DC04 move.w #$10, $6166(a5) */
    r->d[0] = 0x0u;                                                    /* 0x01DC0A moveq #$0, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a2 + 0xAEu));                  /* 0x01DC0C move.w $ae(a2), d1 */
    push_long(m, r, r->a[1]);                                          /* 0x01DC10 movem.l a1, -(a7) */
    push_long(m, r, 0x01DC1Au);                                        /* 0x01DC14 jsr $4d7d6.l */
    if (spark(m, r) < 0) return -1;
    r->a[0] = r->a[4];                                                 /* 0x01DC1A movea.l a4, a0 */
    r->a[1] = rd32(m, a2 + 0x6Cu);                                     /* 0x01DC1C movea.l $6c(a2), a1 */
    push_long(m, r, 0x01DC26u);                                        /* 0x01DC20 jsr $3cf3e.l */
    if (Kk_03CF3E(m, r) < 0) return -1;
    a2 = r->a[2]; /* the callee leaves A2 = +0x6C of the victim (normally this fighter) */
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x01DC26 movem.l (a7)+, a1 */
    r->a[7] += 4u;
    if (play_sound(m, r, 0xB3u, 0x01DC38u) < 0) return -1;             /* 0x01DC2A..0x01DC38 jsr $7c16.l, sound 0xB3 */
    if ((int16_t)rd16(m, r->a[3] + 0x60u) >= 0) goto L_01DC4C;         /* 0x01DC3C..0x01DC40 tst.w $60(a3) ; bpl.b $1dc4c */
    wr16(m, a2 + 0x64u, 0x001Eu);                                      /* 0x01DC42 move.w #$1e, $64(a2) */
    wr8(m, r->a[5] + 0x139Au, 0xFFu);                                  /* 0x01DC48 st.b $139a(a5) */
L_01DC4C:
    push_long(m, r, r->a[3]);                                          /* 0x01DC4C movem.l d6/a1/a3, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x01DC54u);                                        /* 0x01DC50 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01DC54:
    r->d[6] = rd32(m, r->a[7]);                                        /* 0x01DC54 movem.l (a7)+, d6/a1/a3 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_01D9F4;                   /* 0x01DC58..0x01DC5C cmpi.w #$ffff, d7 ; bne.w $1d9f4 */
    r->d[7] = 0xFFFFFFFEu;                                             /* 0x01DC60 moveq #$fe, d7 */
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) & 0xFBu));         /* 0x01DC62..0x01DC68 bclr.b #$2, $2(a2) ; bra.w $1d9f4 */
    goto L_01D9F4;
}
