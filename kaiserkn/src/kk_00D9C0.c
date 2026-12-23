/* ROM 0x00D9C0: reaction to a hit: the fighter is thrown up and falls (table at 0x00CD98); 0x0066DE = one frame */
#include "kk_auto.h"

/* ROM 0x00E678: sound of table 0x00E6F4 when the fighter is beaten */
static int sKk_00E678(const f3mem_t *m, f3regs_t *r)
{

    if ((int16_t)rd16(m, r->a[2] + 0x60u) >= 0) { r->a[7] += 4u; return 0; } /* 0x00E678..0x00E67C tst.w $60(a2) ; bpl.b $e6c2 */
    r->a[0] = 0x0000E6F4u;                                             /* 0x00E67E lea.l $e6f4(pc), a0 */
    { r->pc = 0x0000E6A0u; return Kk_00E6A0(m, r); }                   /* 0x00E682 bra.b $e6a0 */
}

int Kk_00D9C0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0000D9C0u: goto L_00D9C0;
    case 0x0000D9D4u: goto L_00D9D4;
    case 0x0000DB1Eu: goto L_00DB1E;
    case 0x0000DC8Eu: goto L_00DC8E;
    default: return -1;
    }

L_00D9C0:
    wr8(m, r->a[2] + 0x3u, (uint8_t)(rd8(m, r->a[2] + 0x3u) & ~0x80u)); /* 0x00D9C0 bclr.b #$7, $3(a2) */
    if (rd8(m, a5 + 0x3C25u) == 0u) goto L_00D9D6;                     /* 0x00D9C6..0x00D9CA tst.b $3c25(a5) ; beq.b $d9d6 */
    push_word(m, r, 0x0001u);                                          /* 0x00D9CC move.w #$1, -(a7) */
    push_long(m, r, 0x0000D9D4u);                                      /* 0x00D9D0 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_00D9D4:
    r->a[7] += 2u;                                                     /* 0x00D9D4 addq.l #$2, a7 */
L_00D9D6:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x60u));             /* 0x00D9D6..0x00D9DA move.w $60(a2), d0 ; bpl.b $da00 */
    if ((int16_t)r->d[0] >= 0) goto L_00DA00;
    wr8(m, a5 + 0x139Au, 0xFFu);                                       /* 0x00D9DC st.b $139a(a5) */
    wr16(m, a5 + 0x13A8u, 0x0200u);                                    /* 0x00D9E0 move.w #$200, $13a8(a5) */
    if ((rd8(m, r->a[2] + 0x3u) & 0x40u) != 0u) goto L_00DA06;         /* 0x00D9E6..0x00D9EC btst.b #$6, $3(a2) ; bne.b $da06 */
    wr16(m, r->a[2] + 0x64u, 0x001Eu);                                 /* 0x00D9EE move.w #$1e, $64(a2) */
    wr16(m, rd32(m, r->a[2] + 0x6Cu) + 0x64u, 0x001Eu);                /* 0x00D9F4 move.w #$1e, ([$6c, a2], $64) */
    goto L_00DA06;                                                     /* 0x00D9FE bra.b $da06 */
L_00DA00:
    wr16(m, a5 + 0x13A8u, 0x0028u);                                    /* 0x00DA00 move.w #$28, $13a8(a5) */
L_00DA06:
    push_long(m, r, 0x0000DA0Au);                                      /* 0x00DA06 jsr $7c74.w */
    if (Kk_007C74(m, r) < 0) return -1;
    if (rd16(m, r->a[2] + 0x64u) == 0u) goto L_00DA14;                 /* 0x00DA0A..0x00DA0E tst.w $64(a2) ; beq.b $da14 */
    push_long(m, r, 0x0000DA14u);                                      /* 0x00DA10 jsr $e66c(pc) */
    if (Kk_00E66C(m, r) < 0) return -1;
L_00DA14:
    push_long(m, r, r->d[0]);                                          /* 0x00DA14 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x00C6u);                              /* 0x00DA18 move.w #$c6, d0 */
    push_long(m, r, 0x0000DA22u);                                      /* 0x00DA1C jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x00DA22 movem.l (a7)+, d0 */
    wr32(m, r->a[2] + 0x34u, 0u);                                      /* 0x00DA26 clr.l $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                      /* 0x00DA2A clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                      /* 0x00DA2E clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                      /* 0x00DA32 clr.l $40(a2) */
    wr16(m, r->a[2] + 0x1Eu, rd16(m, r->a[2] + 0x22u));                /* 0x00DA36 move.w $22(a2), $1e(a2) */
    wr16(m, r->a[2] + 0xA8u, 0u);                                      /* 0x00DA3C clr.w $a8(a2) */
    wr32(m, r->a[2] + 0x7Cu, 0u);                                      /* 0x00DA40 clr.l $7c(a2) */
    wr32(m, r->a[2] + 0x80u, 0u);                                      /* 0x00DA44 clr.l $80(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x00DA48 clr.w $62(a2) */
    if ((int32_t)rd32(m, r->a[2] + 0x8u) >= 65536) goto L_00DA5E;      /* 0x00DA4C..0x00DA54 cmpi.l #$10000, $8(a2) ; bge.b $da5e */
    wr32(m, r->a[2] + 0x8u, 0x00010000u);                              /* 0x00DA56 move.l #$10000, $8(a2) */
L_00DA5E:
    if ((rd8(m, r->a[2] + 0x84u) & 0x1u) != 0u) goto L_00DA70;         /* 0x00DA5E..0x00DA64 btst.b #$0, $84(a2) ; bne.b $da70 */
    goto L_00DA70;                                                     /* 0x00DA66 bra.b $da70 */
L_00DA68:
    if (rd8(m, r->a[4] + 0x6u) != 0u) goto L_00DB26;                   /* 0x00DA68..0x00DA6C tst.b $6(a4) ; bne.w $db26 */
L_00DA70:
    if ((rd8(m, r->a[2] + 0x3u) & 0x8u) != 0u) goto L_00DA8A;          /* 0x00DA70..0x00DA76 btst.b #$3, $3(a2) ; bne.b $da8a */
    if (rd16(m, r->a[2] + 0x62u) != 0x0006u) goto L_00DA8A;            /* 0x00DA78..0x00DA7E cmpi.w #$6, $62(a2) ; bne.b $da8a */
    wr8(m, r->a[2] + 0x3u, (uint8_t)(rd8(m, r->a[2] + 0x3u) | 0x8u));  /* 0x00DA80 bset.b #$3, $3(a2) */
    push_long(m, r, 0x0000DA8Au);                                      /* 0x00DA86 jsr $e678(pc) */
    if (sKk_00E678(m, r) < 0) return -1;
L_00DA8A:
    r->a[0] = rd32(m, r->a[2] + 0xAAu);                                /* 0x00DA8A movea.l $aa(a2), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x56u));             /* 0x00DA8E move.w $56(a2), d0 */
    r->d[6] = set_word(r->d[6], rd16(m, 0x0000D898u + (uint32_t)(int32_t)(int16_t)r->d[0] * 8u)); /* 0x00DA92 move.w $fe04(a16, d0.w * 8), d6 */
    r->d[7] = set_word(r->d[7], rd16(m, 0x0000D89Au + (uint32_t)(int32_t)(int16_t)r->d[0] * 8u)); /* 0x00DA98 move.w $fe00(a16, d0.w * 8), d7 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) == 0u) goto L_00DAA8;          /* 0x00DA9E..0x00DAA4 btst.b #$0, $c(a2) ; beq.b $daa8 */
    r->d[6] = set_word(r->d[6], (uint16_t)(0u - (uint16_t)r->d[6]));   /* 0x00DAA6 neg.w d6 */
L_00DAA8:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x62u));             /* 0x00DAA8 move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)r->d[0] >> 1));    /* 0x00DAAC asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0003u)); /* 0x00DAAE andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x12F7u)); /* 0x00DAB2 addi.w #$12f7, d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x00DAB6 move.w d0, (a0)+ */
    r->a[0] += 2u;
    wr16(m, r->a[0], (uint16_t)r->d[6]);                               /* 0x00DAB8 move.w d6, (a0)+ */
    r->a[0] += 2u;
    wr16(m, r->a[0], (uint16_t)r->d[7]);                               /* 0x00DABA move.w d7, (a0)+ */
    r->a[0] += 2u;
    wr16(m, r->a[0], rd16(m, r->a[2] + 0x10u));                        /* 0x00DABC move.w $10(a2), (a0)+ */
    r->a[0] += 2u;
    r->d[0] = 6u;                                                      /* 0x00DAC0 moveq #$6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | rd16(m, r->a[2] + 0xCu))); /* 0x00DAC2 or.w $c(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x00DAC6 move.w d0, (a0)+ */
    r->a[0] += 2u;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x56u));             /* 0x00DAC8 move.w $56(a2), d0 */
    r->d[6] = set_word(r->d[6], rd16(m, 0x0000D89Cu + (uint32_t)(int32_t)(int16_t)r->d[0] * 8u)); /* 0x00DACC move.w $fdce(a16, d0.w * 8), d6 */
    r->d[7] = set_word(r->d[7], rd16(m, 0x0000D89Eu + (uint32_t)(int32_t)(int16_t)r->d[0] * 8u)); /* 0x00DAD2 move.w $fdca(a16, d0.w * 8), d7 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) == 0u) goto L_00DAE2;          /* 0x00DAD8..0x00DADE btst.b #$0, $c(a2) ; beq.b $dae2 */
    r->d[6] = set_word(r->d[6], (uint16_t)(0u - (uint16_t)r->d[6]));   /* 0x00DAE0 neg.w d6 */
L_00DAE2:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x62u));             /* 0x00DAE2 move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)r->d[0] >> 1));    /* 0x00DAE6 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0003u)); /* 0x00DAE8 andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x12FBu)); /* 0x00DAEC addi.w #$12fb, d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x00DAF0 move.w d0, (a0)+ */
    r->a[0] += 2u;
    wr16(m, r->a[0], (uint16_t)r->d[6]);                               /* 0x00DAF2 move.w d6, (a0)+ */
    r->a[0] += 2u;
    wr16(m, r->a[0], (uint16_t)r->d[7]);                               /* 0x00DAF4 move.w d7, (a0)+ */
    r->a[0] += 2u;
    wr16(m, r->a[0], rd16(m, r->a[2] + 0x10u));                        /* 0x00DAF6 move.w $10(a2), (a0)+ */
    r->a[0] += 2u;
    r->d[0] = 6u;                                                      /* 0x00DAFA moveq #$6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | rd16(m, r->a[2] + 0xCu))); /* 0x00DAFC or.w $c(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x00DB00 move.w d0, (a0)+ */
    r->a[0] += 2u;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x62u));             /* 0x00DB02 move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0003u)); /* 0x00DB06 andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x0000D9B8u + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x00DB0A move.w $feac(a16, d0.w * 2), d0 */
    push_long(m, r, 0x0000DB16u);                                      /* 0x00DB10 jsr $fea6(a16, d0.w) */
    switch (0x0000D9B8u + (uint32_t)(int32_t)(int16_t)r->d[0]) {
    case 0x0000EAA6u: r->pc = 0x0000EAA6u; if (Kk_00EAA6(m, r) < 0) return -1; break;
    case 0x0000EDE0u: r->pc = 0x0000EDE0u; if (Kk_00EDE0(m, r) < 0) return -1; break;
    case 0x0000E78Eu: r->pc = 0x0000E78Eu; if (Kk_00E78E(m, r) < 0) return -1; break;
    default: return -1;
    }
    push_long(m, r, r->d[6]);                                          /* 0x00DB16 movem.l d6, -(a7) */
    push_long(m, r, 0x0000DB1Eu);                                      /* 0x00DB1A jsr $66de.w */
    r->pc = 0x000066DEu;
    return 0;
L_00DB1E:
    r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x00DB1E movem.l (a7)+, d6 */
    goto L_00DA68;                                                     /* 0x00DB22 bra.w $da68 */
L_00DB26:
    wr32(m, r->a[2] + 0x34u, 0x00020000u);                             /* 0x00DB26 move.l #$20000, $34(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0x00050000u);                             /* 0x00DB2E move.l #$50000, $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0xFFFFC000u);                             /* 0x00DB36 move.l #$ffffc000, $40(a2) */
    wr16(m, r->a[2] + 0x1Eu, rd16(m, r->a[2] + 0x20u));                /* 0x00DB3E move.w $20(a2), $1e(a2) */
    wr8(m, r->a[2] + 0x84u, (uint8_t)(rd8(m, r->a[2] + 0x84u) | 0x1u)); /* 0x00DB44 bset.b #$0, $84(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, rd32(m, r->a[2] + 0x6Cu) + 0x4u)); /* 0x00DB4A move.w ([$6c, a2], $4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, r->a[2] + 0x4u))); /* 0x00DB52..0x00DB56 sub.w $4(a2), d0 ; bmi.b $db6c */
    if ((int16_t)r->d[0] < 0) goto L_00DB6C;
    wr32(m, r->a[2] + 0x34u, (uint32_t)(0u - rd32(m, r->a[2] + 0x34u))); /* 0x00DB58 neg.l $34(a2) */
    wr8(m, r->a[2] + 0x84u, (uint8_t)(rd8(m, r->a[2] + 0x84u) & ~0x1u)); /* 0x00DB5C bclr.b #$0, $84(a2) */
    goto L_00DB6C;                                                     /* 0x00DB62 bra.b $db6c */
L_00DB64:
    if ((int32_t)rd32(m, r->a[2] + 0x8u) <= 0) goto L_00DC92;          /* 0x00DB64..0x00DB68 tst.l $8(a2) ; ble.w $dc92 */
L_00DB6C:
    if ((rd8(m, r->a[2] + 0x3u) & 0x8u) != 0u) goto L_00DB86;          /* 0x00DB6C..0x00DB72 btst.b #$3, $3(a2) ; bne.b $db86 */
    if (rd16(m, r->a[2] + 0x62u) != 0x0006u) goto L_00DB86;            /* 0x00DB74..0x00DB7A cmpi.w #$6, $62(a2) ; bne.b $db86 */
    wr8(m, r->a[2] + 0x3u, (uint8_t)(rd8(m, r->a[2] + 0x3u) | 0x8u));  /* 0x00DB7C bset.b #$3, $3(a2) */
    push_long(m, r, 0x0000DB86u);                                      /* 0x00DB82 jsr $e678(pc) */
    if (sKk_00E678(m, r) < 0) return -1;
L_00DB86:
    r->a[0] = rd32(m, r->a[2] + 0xAAu);                                /* 0x00DB86 movea.l $aa(a2), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x56u));             /* 0x00DB8A move.w $56(a2), d0 */
    r->d[6] = set_word(r->d[6], rd16(m, 0x0000D8F8u + (uint32_t)(int32_t)(int16_t)r->d[0] * 8u)); /* 0x00DB8E move.w $fd68(a16, d0.w * 8), d6 */
    r->d[7] = set_word(r->d[7], rd16(m, 0x0000D8FAu + (uint32_t)(int32_t)(int16_t)r->d[0] * 8u)); /* 0x00DB94 move.w $fd64(a16, d0.w * 8), d7 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) == 0u) goto L_00DBA4;          /* 0x00DB9A..0x00DBA0 btst.b #$0, $c(a2) ; beq.b $dba4 */
    r->d[6] = set_word(r->d[6], (uint16_t)(0u - (uint16_t)r->d[6]));   /* 0x00DBA2 neg.w d6 */
L_00DBA4:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x62u));             /* 0x00DBA4 move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)r->d[0] >> 1));    /* 0x00DBA8 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0003u)); /* 0x00DBAA andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x12F7u)); /* 0x00DBAE addi.w #$12f7, d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x00DBB2 move.w d0, (a0)+ */
    r->a[0] += 2u;
    wr16(m, r->a[0], (uint16_t)r->d[6]);                               /* 0x00DBB4 move.w d6, (a0)+ */
    r->a[0] += 2u;
    wr16(m, r->a[0], (uint16_t)r->d[7]);                               /* 0x00DBB6 move.w d7, (a0)+ */
    r->a[0] += 2u;
    wr16(m, r->a[0], rd16(m, r->a[2] + 0x10u));                        /* 0x00DBB8 move.w $10(a2), (a0)+ */
    r->a[0] += 2u;
    r->d[0] = 6u;                                                      /* 0x00DBBC moveq #$6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | rd16(m, r->a[2] + 0xCu))); /* 0x00DBBE or.w $c(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x00DBC2 move.w d0, (a0)+ */
    r->a[0] += 2u;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x56u));             /* 0x00DBC4 move.w $56(a2), d0 */
    r->d[6] = set_word(r->d[6], rd16(m, 0x0000D8FCu + (uint32_t)(int32_t)(int16_t)r->d[0] * 8u)); /* 0x00DBC8 move.w $fd32(a16, d0.w * 8), d6 */
    r->d[7] = set_word(r->d[7], rd16(m, 0x0000D8FEu + (uint32_t)(int32_t)(int16_t)r->d[0] * 8u)); /* 0x00DBCE move.w $fd2e(a16, d0.w * 8), d7 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) == 0u) goto L_00DBDE;          /* 0x00DBD4..0x00DBDA btst.b #$0, $c(a2) ; beq.b $dbde */
    r->d[6] = set_word(r->d[6], (uint16_t)(0u - (uint16_t)r->d[6]));   /* 0x00DBDC neg.w d6 */
L_00DBDE:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x62u));             /* 0x00DBDE move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)r->d[0] >> 1));    /* 0x00DBE2 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0003u)); /* 0x00DBE4 andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x12FBu)); /* 0x00DBE8 addi.w #$12fb, d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x00DBEC move.w d0, (a0)+ */
    r->a[0] += 2u;
    wr16(m, r->a[0], (uint16_t)r->d[6]);                               /* 0x00DBEE move.w d6, (a0)+ */
    r->a[0] += 2u;
    wr16(m, r->a[0], (uint16_t)r->d[7]);                               /* 0x00DBF0 move.w d7, (a0)+ */
    r->a[0] += 2u;
    wr16(m, r->a[0], rd16(m, r->a[2] + 0x10u));                        /* 0x00DBF2 move.w $10(a2), (a0)+ */
    r->a[0] += 2u;
    r->d[0] = 6u;                                                      /* 0x00DBF6 moveq #$6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | rd16(m, r->a[2] + 0xCu))); /* 0x00DBF8 or.w $c(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x00DBFC move.w d0, (a0)+ */
    r->a[0] += 2u;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x56u));             /* 0x00DBFE move.w $56(a2), d0 */
    r->d[6] = set_word(r->d[6], rd16(m, 0x0000D958u + (uint32_t)(int32_t)(int16_t)r->d[0] * 8u)); /* 0x00DC02 move.w $fd54(a16, d0.w * 8), d6 */
    r->d[7] = set_word(r->d[7], rd16(m, 0x0000D95Au + (uint32_t)(int32_t)(int16_t)r->d[0] * 8u)); /* 0x00DC08 move.w $fd50(a16, d0.w * 8), d7 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) goto L_00DC18;          /* 0x00DC0E..0x00DC14 btst.b #$0, $c(a2) ; bne.b $dc18 */
    r->d[6] = set_word(r->d[6], (uint16_t)(0u - (uint16_t)r->d[6]));   /* 0x00DC16 neg.w d6 */
L_00DC18:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x62u));             /* 0x00DC18 move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)r->d[0] >> 1));    /* 0x00DC1C asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0003u)); /* 0x00DC1E andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x12FFu)); /* 0x00DC22 addi.w #$12ff, d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x00DC26 move.w d0, (a0)+ */
    r->a[0] += 2u;
    wr16(m, r->a[0], (uint16_t)r->d[6]);                               /* 0x00DC28 move.w d6, (a0)+ */
    r->a[0] += 2u;
    wr16(m, r->a[0], (uint16_t)r->d[7]);                               /* 0x00DC2A move.w d7, (a0)+ */
    r->a[0] += 2u;
    wr16(m, r->a[0], rd16(m, r->a[2] + 0x10u));                        /* 0x00DC2C move.w $10(a2), (a0)+ */
    r->a[0] += 2u;
    r->d[0] = 6u;                                                      /* 0x00DC30 moveq #$6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | rd16(m, r->a[2] + 0xCu))); /* 0x00DC32 or.w $c(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x00DC36 move.w d0, (a0)+ */
    r->a[0] += 2u;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x56u));             /* 0x00DC38 move.w $56(a2), d0 */
    r->d[6] = set_word(r->d[6], rd16(m, 0x0000D95Cu + (uint32_t)(int32_t)(int16_t)r->d[0] * 8u)); /* 0x00DC3C move.w $fd1e(a16, d0.w * 8), d6 */
    r->d[7] = set_word(r->d[7], rd16(m, 0x0000D95Eu + (uint32_t)(int32_t)(int16_t)r->d[0] * 8u)); /* 0x00DC42 move.w $fd1a(a16, d0.w * 8), d7 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) goto L_00DC52;          /* 0x00DC48..0x00DC4E btst.b #$0, $c(a2) ; bne.b $dc52 */
    r->d[6] = set_word(r->d[6], (uint16_t)(0u - (uint16_t)r->d[6]));   /* 0x00DC50 neg.w d6 */
L_00DC52:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x62u));             /* 0x00DC52 move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)r->d[0] >> 1));    /* 0x00DC56 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0003u)); /* 0x00DC58 andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x12FFu)); /* 0x00DC5C addi.w #$12ff, d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x00DC60 move.w d0, (a0)+ */
    r->a[0] += 2u;
    wr16(m, r->a[0], (uint16_t)r->d[6]);                               /* 0x00DC62 move.w d6, (a0)+ */
    r->a[0] += 2u;
    wr16(m, r->a[0], (uint16_t)r->d[7]);                               /* 0x00DC64 move.w d7, (a0)+ */
    r->a[0] += 2u;
    wr16(m, r->a[0], rd16(m, r->a[2] + 0x10u));                        /* 0x00DC66 move.w $10(a2), (a0)+ */
    r->a[0] += 2u;
    r->d[0] = 6u;                                                      /* 0x00DC6A moveq #$6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | rd16(m, r->a[2] + 0xCu))); /* 0x00DC6C or.w $c(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] ^ 0x0100u)); /* 0x00DC70 eori.w #$100, d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x00DC74 move.w d0, (a0)+ */
    r->a[0] += 2u;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x62u));             /* 0x00DC76 move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0003u)); /* 0x00DC7A andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x0000D9B8u + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x00DC7E move.w $fd38(a16, d0.w * 2), d0 */
    push_long(m, r, 0x0000DC8Au);                                      /* 0x00DC84 jsr $fd32(a16, d0.w) */
    switch (0x0000D9B8u + (uint32_t)(int32_t)(int16_t)r->d[0]) {
    case 0x0000EAA6u: r->pc = 0x0000EAA6u; if (Kk_00EAA6(m, r) < 0) return -1; break;
    case 0x0000EDE0u: r->pc = 0x0000EDE0u; if (Kk_00EDE0(m, r) < 0) return -1; break;
    case 0x0000E78Eu: r->pc = 0x0000E78Eu; if (Kk_00E78E(m, r) < 0) return -1; break;
    default: return -1;
    }
    push_long(m, r, 0x0000DC8Eu);                                      /* 0x00DC8A jsr $66de.w */
    r->pc = 0x000066DEu;
    return 0;
L_00DC8E:
    goto L_00DB64;                                                     /* 0x00DC8E bra.w $db64 */
L_00DC92:
    wr8(m, r->a[2] + 0x3u, (uint8_t)(rd8(m, r->a[2] + 0x3u) & ~0x8u)); /* 0x00DC92 bclr.b #$3, $3(a2) */
    push_long(m, r, 0x0000DC9Cu);                                      /* 0x00DC98 jsr $e78e(pc) */
    if (Kk_00E78E(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x001Eu);                              /* 0x00DC9C move.w #$1e, d0 */
    { r->pc = 0x0000CD80u; return 0; }                                 /* 0x00DCA0 bra.w $cd80 */
}
