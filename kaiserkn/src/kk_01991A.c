/* ROM 0x01991A, 0x01993A, 0x01995A, 0x01997A, 0x01999A, 0x019C24: fighter code, moves 3D to 42 of the table 0x0183E2 (A2+0x58): five strengths of
 * a jumping attack that bounces, and a run that ends in a grab. */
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

int Kk_01991A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01993Au: goto L_01993A;
    case 0x01995Au: goto L_01995A;
    case 0x01997Au: goto L_01997A;
    case 0x01999Au: goto L_01999A;
    case 0x019C24u: goto L_019C24;
    case 0x019C38u: goto L_019C38;
    case 0x019AA2u: goto L_019AA2;
    case 0x019B26u: goto L_019B26;
    case 0x019B76u: goto L_019B76;
    case 0x019D50u: goto L_019D50;
    case 0x019DF2u: goto L_019DF2;
    case 0x019F12u: goto L_019F12;
    default: goto L_01991A;
    }
L_01991A:
    wr16(m, a2 + 0x5Au, 0x005Eu);                                      /* 0x01991A move.w #$5e, $5a(a2) */
    wr32(m, a2 + 0x34u, 0x38000u);                                     /* 0x019920 move.l #$38000, $34(a2) */
    wr32(m, a2 + 0x3Cu, 0x90000u);                                     /* 0x019928 move.l #$90000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFB800u);                                  /* 0x019930..0x019938 move.l #$ffffb800, $40(a2) ; bra.b $199b8 */
    goto L_0199B8;
L_01993A:
    wr16(m, a2 + 0x5Au, 0x005Fu);                                      /* 0x01993A move.w #$5f, $5a(a2) */
    wr32(m, a2 + 0x34u, 0x40000u);                                     /* 0x019940 move.l #$40000, $34(a2) */
    wr32(m, a2 + 0x3Cu, 0xB0000u);                                     /* 0x019948 move.l #$b0000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFF9000u);                                  /* 0x019950..0x019958 move.l #$ffff9000, $40(a2) ; bra.b $199b8 */
    goto L_0199B8;
L_01995A:
    wr16(m, a2 + 0x5Au, 0x0060u);                                      /* 0x01995A move.w #$60, $5a(a2) */
    wr32(m, a2 + 0x34u, 0x48000u);                                     /* 0x019960 move.l #$48000, $34(a2) */
    wr32(m, a2 + 0x3Cu, 0xD0000u);                                     /* 0x019968 move.l #$d0000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFF6800u);                                  /* 0x019970..0x019978 move.l #$ffff6800, $40(a2) ; bra.b $199b8 */
    goto L_0199B8;
L_01997A:
    wr16(m, a2 + 0x5Au, 0x0061u);                                      /* 0x01997A move.w #$61, $5a(a2) */
    wr32(m, a2 + 0x34u, 0x50000u);                                     /* 0x019980 move.l #$50000, $34(a2) */
    wr32(m, a2 + 0x3Cu, 0xF0000u);                                     /* 0x019988 move.l #$f0000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFF4000u);                                  /* 0x019990..0x019998 move.l #$ffff4000, $40(a2) ; bra.b $199b8 */
    goto L_0199B8;
L_01999A:
    wr16(m, a2 + 0x5Au, 0x0062u);                                      /* 0x01999A move.w #$62, $5a(a2) */
    wr32(m, a2 + 0x34u, 0x58000u);                                     /* 0x0199A0 move.l #$58000, $34(a2) */
    wr32(m, a2 + 0x3Cu, 0x100000u);                                    /* 0x0199A8 move.l #$100000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFF1800u);                                  /* 0x0199B0 move.l #$ffff1800, $40(a2) */
L_0199B8:
    push_long(m, r, 0x0199BCu);                                        /* 0x0199B8 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    if (play_sound(m, r, 0x51u, 0x0199CAu) < 0) return -1;             /* 0x0199BC..0x0199CA jsr $7c16.l, sound 0x51 */
    if (play_sound(m, r, 0x9Au, 0x0199DCu) < 0) return -1;             /* 0x0199CE..0x0199DC jsr $7c16.l, sound 0x9A */
    wr8(m, a2 + 0x03u, 0u);                                            /* 0x0199E0 clr.b $3(a2) */
    wr16(m, a2 + 0x08u, (uint16_t)(rd16(m, a2 + 0x08u) + 0x0001u));    /* 0x0199E4 addq.w #$1, $8(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x0199E8 clr.l $38(a2) */
    wr16(m, a2 + 0x5Cu, 0x0007u);                                      /* 0x0199EC move.w #$7, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x0199F2 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                           /* 0x0199F6 clr.w $9a(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x0199FA move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x019A00 clr.w $54(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x22u));                          /* 0x019A04 move.w $22(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                      /* 0x019A0A move.w #$30, $a8(a2) */
    push_long(m, r, 0x019A14u);                                        /* 0x019A10 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x04u));                  /* 0x019A14 move.w $4(a2), d0 */
    wr16(m, a2 + 0xC4u, (uint16_t)r->d[0]);                            /* 0x019A18 move.w d0, $c4(a2) */
    wr16(m, a2 + 0xC6u, (uint16_t)r->d[0]);                            /* 0x019A1C move.w d0, $c6(a2) */
    wr16(m, a2 + 0xC8u, (uint16_t)r->d[0]);                            /* 0x019A20 move.w d0, $c8(a2) */
    wr16(m, a2 + 0xCAu, (uint16_t)r->d[0]);                            /* 0x019A24 move.w d0, $ca(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x08u));                  /* 0x019A28 move.w $8(a2), d0 */
    wr16(m, a2 + 0xD0u, (uint16_t)r->d[0]);                            /* 0x019A2C move.w d0, $d0(a2) */
    wr16(m, a2 + 0xD2u, (uint16_t)r->d[0]);                            /* 0x019A30 move.w d0, $d2(a2) */
    wr16(m, a2 + 0xD4u, (uint16_t)r->d[0]);                            /* 0x019A34 move.w d0, $d4(a2) */
    wr16(m, a2 + 0xD6u, (uint16_t)r->d[0]);                            /* 0x019A38 move.w d0, $d6(a2) */
    r->d[6] = 0x0u;                                                    /* 0x019A3C moveq #$0, d6 */
    r->d[7] = 0x0u;                                                    /* 0x019A3E moveq #$0, d7 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_019A4C;             /* 0x019A40..0x019A46 btst.b #$0, $c(a2) ; beq.b $19a4c */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x019A48 neg.l $34(a2) */
L_019A4C:
    if (rd16(m, a2 + 0x54u) != 0u) goto L_019ADA;                      /* 0x019A4C..0x019A50 tst.w $54(a2) ; bne.w $19ada */
    if (rd32(m, a2 + 0x08u) == 0u) goto L_019B32;                      /* 0x019A54..0x019A58 tst.l $8(a2) ; beq.w $19b32 */
    if ((uint16_t)r->d[7] != 0u) goto L_019A70;                        /* 0x019A5C..0x019A5E tst.w d7 ; bne.b $19a70 */
    if ((int32_t)rd32(m, a2 + 0x3Cu) > 0) goto L_019A96;               /* 0x019A60..0x019A64 tst.l $3c(a2) ; bgt.b $19a96 */
    r->a[4] += 0x10u;                                                  /* 0x019A66 lea.l $10(a4), a4 */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x019A6A clr.w $62(a2) */
    r->d[7] = 0xFFFFFFFFu;                                             /* 0x019A6E moveq #$ff, d7 */
L_019A70:
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x019A70 clr.l $38(a2) */
    if ((rd8(m, a2 + 0x67u) & 0x04u) != 0u) goto L_019A86;             /* 0x019A74..0x019A7A btst.b #$2, $67(a2) ; bne.b $19a86 */
    wr32(m, a2 + 0x38u, 0x2000u);                                      /* 0x019A7C..0x019A84 move.l #$2000, $38(a2) ; bra.b $19a96 */
    goto L_019A96;
L_019A86:
    if ((rd8(m, a2 + 0x67u) & 0x08u) != 0u) goto L_019A96;             /* 0x019A86..0x019A8C btst.b #$3, $67(a2) ; bne.b $19a96 */
    wr32(m, a2 + 0x38u, 0xFFFFE000u);                                  /* 0x019A8E move.l #$ffffe000, $38(a2) */
L_019A96:
    push_long(m, r, 0x019A9Au);                                        /* 0x019A96 jsr $19ba6(pc) */
    goto L_019BA6;
L_019A9A:
    push_long(m, r, r->d[6]);                                          /* 0x019A9A movem.l d6, -(a7) */
    push_long(m, r, 0x019AA2u);                                        /* 0x019A9E jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_019AA2:
    r->d[6] = rd32(m, r->a[7]);                                        /* 0x019AA2 movem.l (a7)+, d6 */
    r->a[7] += 4u;
    wr16(m, a2 + 0xCAu, rd16(m, a2 + 0xC8u));                          /* 0x019AA6 move.w $c8(a2), $ca(a2) */
    wr16(m, a2 + 0xC8u, rd16(m, a2 + 0xC6u));                          /* 0x019AAC move.w $c6(a2), $c8(a2) */
    wr16(m, a2 + 0xC6u, rd16(m, a2 + 0xC4u));                          /* 0x019AB2 move.w $c4(a2), $c6(a2) */
    wr16(m, a2 + 0xC4u, rd16(m, a2 + 0x04u));                          /* 0x019AB8 move.w $4(a2), $c4(a2) */
    wr16(m, a2 + 0xD6u, rd16(m, a2 + 0xD4u));                          /* 0x019ABE move.w $d4(a2), $d6(a2) */
    wr16(m, a2 + 0xD4u, rd16(m, a2 + 0xD2u));                          /* 0x019AC4 move.w $d2(a2), $d4(a2) */
    wr16(m, a2 + 0xD2u, rd16(m, a2 + 0xD0u));                          /* 0x019ACA move.w $d0(a2), $d2(a2) */
    wr16(m, a2 + 0xD0u, rd16(m, a2 + 0x08u));                          /* 0x019AD0..0x019AD6 move.w $8(a2), $d0(a2) ; bra.w $19a4c */
    goto L_019A4C;
L_019ADA:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x019ADA clr.w $5c(a2) */
    wr16(m, a2 + 0x5Au, 0x0063u);                                      /* 0x019ADE move.w #$63, $5a(a2) */
    push_long(m, r, 0x019AE8u);                                        /* 0x019AE4 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr16(m, a2 + 0x08u, (uint16_t)(rd16(m, a2 + 0x08u) + 0x0001u));    /* 0x019AE8 addq.w #$1, $8(a2) */
    wr32(m, a2 + 0x34u, 0x10000u);                                     /* 0x019AEC move.l #$10000, $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x019AF4 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0x40000u);                                     /* 0x019AF8 move.l #$40000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFC000u);                                  /* 0x019B00 move.l #$ffffc000, $40(a2) */
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x019B08 clr.w $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x019B0C clr.w $62(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_019B1C;             /* 0x019B10..0x019B16 btst.b #$0, $c(a2) ; bne.b $19b1c */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x019B18 neg.l $34(a2) */
L_019B1C:
    if (rd32(m, a2 + 0x08u) == 0u) goto L_019B28;                      /* 0x019B1C..0x019B20 tst.l $8(a2) ; beq.b $19b28 */
    push_long(m, r, 0x019B26u);                                        /* 0x019B22 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_019B26:
    goto L_019B1C;                                                     /* 0x019B26 bra.b $19b1c */
L_019B28:
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                          /* 0x019B28..0x019B2E move.w $bc(a2), $1c(a2) ; jmp $5a74.w */
    r->pc = 0x005A74u; return 0;
L_019B32:
    wr16(m, a2 + 0x5Au, 0x0064u);                                      /* 0x019B32 move.w #$64, $5a(a2) */
    push_long(m, r, 0x019B3Cu);                                        /* 0x019B38 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0x20000u);                                     /* 0x019B3C move.l #$20000, $34(a2) */
    wr32(m, a2 + 0x38u, 0xFFFFF000u);                                  /* 0x019B44 move.l #$fffff000, $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x019B4C clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x019B50 clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x019B54 clr.w $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x019B58 clr.w $62(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_019B6C;             /* 0x019B5C..0x019B62 btst.b #$0, $c(a2) ; beq.b $19b6c */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x019B64 neg.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u - rd32(m, a2 + 0x38u));                     /* 0x019B68 neg.l $38(a2) */
L_019B6C:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_019B78;                      /* 0x019B6C..0x019B70 tst.w $5e(a2) ; bne.b $19b78 */
    push_long(m, r, 0x019B76u);                                        /* 0x019B72 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_019B76:
    goto L_019B6C;                                                     /* 0x019B76 bra.b $19b6c */
L_019B78:
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x019B78 clr.w $5e(a2) */
    wr16(m, a2 + 0xA8u, 0u);                                           /* 0x019B7C clr.w $a8(a2) */
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                          /* 0x019B80 move.w $bc(a2), $1c(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x019B86 move.w $20(a2), $1e(a2) */
    if ((rd8(m, a2 + 0x67u) & 0x02u) != 0u) { r->pc = 0x0183D4u; return 0; } /* 0x019B8C..0x019B92 btst.b #$1, $67(a2) ; bne.w $183d4 */
    wr16(m, a2 + 0x9Au, 0x0032u);                                      /* 0x019B96 move.w #$32, $9a(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x22u));                          /* 0x019B9C..0x019BA2 move.w $22(a2), $1e(a2) ; bra.w $183d4 */
    r->pc = 0x0183D4u; return 0;
L_019BA6:
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x019BA6 movea.l $aa(a2), a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)0x000Au;                    /* 0x019BAA adda.w #$a, a0 */
    if ((r->d[6] & 0x01u) != 0u) goto L_019BEC;                        /* 0x019BAE..0x019BB2 btst.b #$0, d6 ; bne.b $19bec */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x02u));             /* 0x019BB4 move.w $2(a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x16u))); /* 0x019BB8 add.w $16(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x019BBC move.w d0, (a0)+ */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0xC8u));                  /* 0x019BBE move.w $c8(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x04u))); /* 0x019BC2 sub.w $4(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x34u))); /* 0x019BC6 sub.w $34(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x019BCA move.w d0, (a0)+ */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0xD4u));                  /* 0x019BCC move.w $d4(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x08u))); /* 0x019BD0 sub.w $8(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x3Cu))); /* 0x019BD4 sub.w $3c(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x019BD8 move.w d0, (a0)+ */
    wr16(m, r->a[0], 0x0009u); r->a[0] += 2u;                          /* 0x019BDA move.w #$9, (a0)+ */
    r->d[5] = set_word(r->d[5], rd16(m, a2 + 0x12u));                  /* 0x019BDE move.w $12(a2), d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] | rd16(m, a2 + 0x0Cu))); /* 0x019BE2 or.w $c(a2), d5 */
    wr16(m, r->a[0], (uint16_t)r->d[5]); r->a[0] += 2u;                /* 0x019BE6 move.w d5, (a0)+ */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x0001u)); /* 0x019BE8 addq.w #$1, d6 */
    r->pc = rd32(m, r->a[7]);                                          /* 0x019BEA rts */
    r->a[7] += 4u;
    goto L_019A9A;                                                     /* its only caller is the jsr at 0x019A96 above */
L_019BEC:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x02u));             /* 0x019BEC move.w $2(a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x16u))); /* 0x019BF0 add.w $16(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x019BF4 move.w d0, (a0)+ */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0xCAu));                  /* 0x019BF6 move.w $ca(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x04u))); /* 0x019BFA sub.w $4(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x34u))); /* 0x019BFE sub.w $34(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x019C02 move.w d0, (a0)+ */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0xD6u));                  /* 0x019C04 move.w $d6(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x08u))); /* 0x019C08 sub.w $8(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x3Cu))); /* 0x019C0C sub.w $3c(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x019C10 move.w d0, (a0)+ */
    wr16(m, r->a[0], 0x0009u); r->a[0] += 2u;                          /* 0x019C12 move.w #$9, (a0)+ */
    r->d[5] = set_word(r->d[5], rd16(m, a2 + 0x12u));                  /* 0x019C16 move.w $12(a2), d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] | rd16(m, a2 + 0x0Cu))); /* 0x019C1A or.w $c(a2), d5 */
    wr16(m, r->a[0], (uint16_t)r->d[5]);                               /* 0x019C1E move.w d5, (a0) */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x0001u)); /* 0x019C20 addq.w #$1, d6 */
    r->pc = rd32(m, r->a[7]);                                          /* 0x019C22 rts */
    r->a[7] += 4u;
    goto L_019A9A;                                                     /* its only caller is the jsr at 0x019A96 above */
L_019C24:
    wr16(m, a2 + 0x5Au, 0x0065u);                                      /* 0x019C24 move.w #$65, $5a(a2) */
    push_long(m, r, 0x019C2Eu);                                        /* 0x019C2A jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    if (rd16(m, 0x1FFFFEu) != 0x0001u) goto L_019C4A;                  /* 0x019C2E..0x019C36 cmpi.w #$1, $1ffffe.l ; bne.b $19c4a ; the ROM word is 3: the game never plays the sound (entry 0x019C38 only for the capture) */
L_019C38:
    if (play_sound(m, r, 0xE4u, 0x019C46u) < 0) return -1;             /* 0x019C38..0x019C46 jsr $7c16.l, sound 0xE4 */
L_019C4A:
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x019C4A clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x019C4E clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x019C52 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x019C56 clr.l $40(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x019C5A move.w #$b, $10(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x019C60 clr.w $62(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x019C64 clr.w $54(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x04u));                  /* 0x019C68 move.w $4(a2), d0 */
    wr16(m, a2 + 0xC4u, (uint16_t)r->d[0]);                            /* 0x019C6C move.w d0, $c4(a2) */
    wr16(m, a2 + 0xC6u, (uint16_t)r->d[0]);                            /* 0x019C70 move.w d0, $c6(a2) */
    wr16(m, a2 + 0xC8u, (uint16_t)r->d[0]);                            /* 0x019C74 move.w d0, $c8(a2) */
    wr16(m, a2 + 0xCAu, (uint16_t)r->d[0]);                            /* 0x019C78 move.w d0, $ca(a2) */
    wr16(m, a2 + 0xCCu, (uint16_t)r->d[0]);                            /* 0x019C7C move.w d0, $cc(a2) */
    wr16(m, a2 + 0xCEu, (uint16_t)r->d[0]);                            /* 0x019C80 move.w d0, $ce(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x08u));                  /* 0x019C84 move.w $8(a2), d0 */
    wr16(m, a2 + 0xD0u, (uint16_t)r->d[0]);                            /* 0x019C88 move.w d0, $d0(a2) */
    wr16(m, a2 + 0xD2u, (uint16_t)r->d[0]);                            /* 0x019C8C move.w d0, $d2(a2) */
    wr16(m, a2 + 0xD4u, (uint16_t)r->d[0]);                            /* 0x019C90 move.w d0, $d4(a2) */
    wr16(m, a2 + 0xD6u, (uint16_t)r->d[0]);                            /* 0x019C94 move.w d0, $d6(a2) */
    wr16(m, a2 + 0xD8u, (uint16_t)r->d[0]);                            /* 0x019C98 move.w d0, $d8(a2) */
    wr16(m, a2 + 0xDAu, (uint16_t)r->d[0]);                            /* 0x019C9C move.w d0, $da(a2) */
    r->d[6] = 0x0u;                                                    /* 0x019CA0 moveq #$0, d6 */
    r->d[7] = set_word(r->d[7], 0x0046u);                              /* 0x019CA2 move.w #$46, d7 */
    push_long(m, r, 0x019CAAu);                                        /* 0x019CA6 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
L_019CAA:
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 0x0001u)); /* 0x019CAA subq.w #$1, d7 */
    if ((int16_t)(uint16_t)r->d[7] < 0) goto L_019DA0;                 /* 0x019CAC bmi.w $19da0 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_019CD8;                      /* 0x019CB0..0x019CB4 tst.l $34(a2) ; bne.b $19cd8 */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_019D48;                  /* 0x019CB6..0x019CBA tst.b $6(a4) ; beq.w $19d48 */
    wr16(m, a2 + 0x5Cu, 0x0004u);                                      /* 0x019CBE move.w #$4, $5c(a2) */
    wr32(m, a2 + 0x34u, 0x60000u);                                     /* 0x019CC4 move.l #$60000, $34(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_019CD8;             /* 0x019CCC..0x019CD2 btst.b #$0, $c(a2) ; beq.b $19cd8 */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x019CD4 neg.l $34(a2) */
L_019CD8:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x0Cu);            /* 0x019CD8 move.b $c(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x01u); /* 0x019CDC andi.b #$1, d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)r->d[0];              /* 0x019CE0 move.b d0, d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] << 1); /* 0x019CE2 lsl.b #$1, d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] | (uint8_t)r->d[1]); /* 0x019CE4 or.b d1, d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a2 + 0x01u);            /* 0x019CE6 move.b $1(a2), d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] & 0x03u); /* 0x019CEA andi.b #$3, d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] ^ (uint8_t)r->d[1]); /* 0x019CEE eor.b d1, d0 */
    if ((uint8_t)r->d[0] == 0x02u) goto L_019DA0;                      /* 0x019CF0..0x019CF4 cmpi.b #$2, d0 ; beq.w $19da0 */
    push_long(m, r, 0x019CFCu);                                        /* 0x019CF8 jsr $19fa0(pc) */
    if (Kk_019FA0(m, r) < 0) return -1;
    push_long(m, r, 0x019D00u);                                        /* 0x019CFC jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0x50) goto L_019D12;              /* 0x019D00..0x019D04 cmpi.w #$50, d0 ; bgt.b $19d12 */
    if ((int8_t)rd8(m, rd32(m, a2 + 0x6Cu)) >= 0) goto L_019E4C;       /* 0x019D06..0x019D0E tst.b ([$6c, a2]) ; bpl.w $19e4c */
L_019D12:
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x62u));                  /* 0x019D12 move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0007u)); /* 0x019D16 andi.w #$7, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_019D48;                        /* 0x019D1A bne.b $19d48 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x04u));                  /* 0x019D1C move.w $4(a2), d0 */
    push_long(m, r, r->d[0]);                                          /* 0x019D20 move.l d0, -(a7) */
    push_word(m, r, 0x0026u);                                          /* 0x019D22 move.w #$26, -(a7) */
    push_long(m, r, 0x019D2Au);                                        /* 0x019D26 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x019D2A addq.l #$6, a7 */
    r->d[0] = set_word(r->d[0], 0x009Cu);                              /* 0x019D2C move.w #$9c, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[6])); /* 0x019D30 add.w d6, d0 */
    push_long(m, r, r->d[0]);                                          /* 0x019D32 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0]);                    /* 0x019D36 move.w d0, d0 */
    push_long(m, r, 0x019D3Eu);                                        /* 0x019D38 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x019D3E movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x0001u)); /* 0x019D42 addq.w #$1, d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] & 0x0001u)); /* 0x019D44 andi.w #$1, d6 */
L_019D48:
    push_long(m, r, r->d[6]);                                          /* 0x019D48 movem.l d6, -(a7) */
    push_long(m, r, 0x019D50u);                                        /* 0x019D4C jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_019D50:
    r->d[6] = rd32(m, r->a[7]);                                        /* 0x019D50 movem.l (a7)+, d6 */
    r->a[7] += 4u;
    wr16(m, a2 + 0xCEu, rd16(m, a2 + 0xCCu));                          /* 0x019D54 move.w $cc(a2), $ce(a2) */
    wr16(m, a2 + 0xCCu, rd16(m, a2 + 0xCAu));                          /* 0x019D5A move.w $ca(a2), $cc(a2) */
    wr16(m, a2 + 0xCAu, rd16(m, a2 + 0xC8u));                          /* 0x019D60 move.w $c8(a2), $ca(a2) */
    wr16(m, a2 + 0xC8u, rd16(m, a2 + 0xC6u));                          /* 0x019D66 move.w $c6(a2), $c8(a2) */
    wr16(m, a2 + 0xC6u, rd16(m, a2 + 0xC4u));                          /* 0x019D6C move.w $c4(a2), $c6(a2) */
    wr16(m, a2 + 0xC4u, rd16(m, a2 + 0x04u));                          /* 0x019D72 move.w $4(a2), $c4(a2) */
    wr16(m, a2 + 0xDAu, rd16(m, a2 + 0xD8u));                          /* 0x019D78 move.w $d8(a2), $da(a2) */
    wr16(m, a2 + 0xD8u, rd16(m, a2 + 0xD6u));                          /* 0x019D7E move.w $d6(a2), $d8(a2) */
    wr16(m, a2 + 0xD6u, rd16(m, a2 + 0xD4u));                          /* 0x019D84 move.w $d4(a2), $d6(a2) */
    wr16(m, a2 + 0xD4u, rd16(m, a2 + 0xD2u));                          /* 0x019D8A move.w $d2(a2), $d4(a2) */
    wr16(m, a2 + 0xD2u, rd16(m, a2 + 0xD0u));                          /* 0x019D90 move.w $d0(a2), $d2(a2) */
    wr16(m, a2 + 0xD0u, rd16(m, a2 + 0x08u));                          /* 0x019D96..0x019D9C move.w $8(a2), $d0(a2) ; bra.w $19caa */
    goto L_019CAA;
L_019DA0:
    wr16(m, a2 + 0x5Au, 0x0066u);                                      /* 0x019DA0 move.w #$66, $5a(a2) */
    push_long(m, r, 0x019DAAu);                                        /* 0x019DA6 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr32(m, a2 + 0x38u, 0xFFFFC000u);                                  /* 0x019DAA move.l #$ffffc000, $38(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x019DB2 clr.w $5e(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x019DB6 clr.w $62(a2) */
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x019DBA clr.w $5c(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_019DCA;             /* 0x019DBE..0x019DC4 btst.b #$0, $c(a2) ; beq.b $19dca */
    wr32(m, a2 + 0x38u, 0u - rd32(m, a2 + 0x38u));                     /* 0x019DC6 neg.l $38(a2) */
L_019DCA:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_019E3C;                      /* 0x019DCA..0x019DCE tst.w $5e(a2) ; bne.b $19e3c */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x62u));                  /* 0x019DD0 move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0003u)); /* 0x019DD4 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_019DEA;                        /* 0x019DD8 bne.b $19dea */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x04u));                  /* 0x019DDA move.w $4(a2), d0 */
    push_long(m, r, r->d[0]);                                          /* 0x019DDE move.l d0, -(a7) */
    push_word(m, r, 0x0026u);                                          /* 0x019DE0 move.w #$26, -(a7) */
    push_long(m, r, 0x019DE8u);                                        /* 0x019DE4 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x019DE8 addq.l #$6, a7 */
L_019DEA:
    push_long(m, r, 0x019DEEu);                                        /* 0x019DEA jsr $19fa0(pc) */
    if (Kk_019FA0(m, r) < 0) return -1;
    push_long(m, r, 0x019DF2u);                                        /* 0x019DEE jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_019DF2:
    wr16(m, a2 + 0xCEu, rd16(m, a2 + 0xCCu));                          /* 0x019DF2 move.w $cc(a2), $ce(a2) */
    wr16(m, a2 + 0xCCu, rd16(m, a2 + 0xCAu));                          /* 0x019DF8 move.w $ca(a2), $cc(a2) */
    wr16(m, a2 + 0xCAu, rd16(m, a2 + 0xC8u));                          /* 0x019DFE move.w $c8(a2), $ca(a2) */
    wr16(m, a2 + 0xC8u, rd16(m, a2 + 0xC6u));                          /* 0x019E04 move.w $c6(a2), $c8(a2) */
    wr16(m, a2 + 0xC6u, rd16(m, a2 + 0xC4u));                          /* 0x019E0A move.w $c4(a2), $c6(a2) */
    wr16(m, a2 + 0xC4u, rd16(m, a2 + 0x04u));                          /* 0x019E10 move.w $4(a2), $c4(a2) */
    wr16(m, a2 + 0xDAu, rd16(m, a2 + 0xD8u));                          /* 0x019E16 move.w $d8(a2), $da(a2) */
    wr16(m, a2 + 0xD8u, rd16(m, a2 + 0xD6u));                          /* 0x019E1C move.w $d6(a2), $d8(a2) */
    wr16(m, a2 + 0xD6u, rd16(m, a2 + 0xD4u));                          /* 0x019E22 move.w $d4(a2), $d6(a2) */
    wr16(m, a2 + 0xD4u, rd16(m, a2 + 0xD2u));                          /* 0x019E28 move.w $d2(a2), $d4(a2) */
    wr16(m, a2 + 0xD2u, rd16(m, a2 + 0xD0u));                          /* 0x019E2E move.w $d0(a2), $d2(a2) */
    wr16(m, a2 + 0xD0u, rd16(m, a2 + 0x08u));                          /* 0x019E34..0x019E3A move.w $8(a2), $d0(a2) ; bra.b $19dca */
    goto L_019DCA;
L_019E3C:
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x019E3C clr.w $5e(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x019E40 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x019E44..0x019E48 clr.l $38(a2) ; bra.w $183d4 */
    r->pc = 0x0183D4u; return 0;
L_019E4C:
    if ((rd8(m, rd32(m, a2 + 0x6Cu)) & 0x04u) != 0u) goto L_019DA0;    /* 0x019E4C..0x019E56 btst.b #$2, ([$6c, a2]) ; bne.w $19da0 */
    wr16(m, a2 + 0x5Au, 0x0067u);                                      /* 0x019E5A move.w #$67, $5a(a2) */
    push_long(m, r, 0x019E64u);                                        /* 0x019E60 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0x40000u);                                     /* 0x019E64 move.l #$40000, $34(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x019E6C clr.w $5e(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x019E70 clr.w $62(a2) */
    wr32(m, a2 + 0xB8u, 0x19F76u);                                     /* 0x019E74 move.l #$19f76, $b8(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_019E88;             /* 0x019E7C..0x019E82 btst.b #$0, $c(a2) ; beq.b $19e88 */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x019E84 neg.l $34(a2) */
L_019E88:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_019F62;                      /* 0x019E88..0x019E8C tst.w $5e(a2) ; bne.w $19f62 */
    if (rd16(m, a2 + 0x38u) != 0u) goto L_019EB0;                      /* 0x019E90..0x019E94 tst.w $38(a2) ; bne.b $19eb0 */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_019ECC;                  /* 0x019E96..0x019E9A tst.b $6(a4) ; beq.b $19ecc */
    wr32(m, a2 + 0x38u, 0xFFFFC000u);                                  /* 0x019E9C move.l #$ffffc000, $38(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_019EB0;             /* 0x019EA4..0x019EAA btst.b #$0, $c(a2) ; beq.b $19eb0 */
    wr32(m, a2 + 0x38u, 0u - rd32(m, a2 + 0x38u));                     /* 0x019EAC neg.l $38(a2) */
L_019EB0:
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x62u));                  /* 0x019EB0 move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0003u)); /* 0x019EB4 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_019F02;                        /* 0x019EB8 bne.b $19f02 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x04u));                  /* 0x019EBA move.w $4(a2), d0 */
    push_long(m, r, r->d[0]);                                          /* 0x019EBE move.l d0, -(a7) */
    push_word(m, r, 0x0026u);                                          /* 0x019EC0 move.w #$26, -(a7) */
    push_long(m, r, 0x019EC8u);                                        /* 0x019EC4 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x019EC8..0x019ECA addq.l #$6, a7 ; bra.b $19f02 */
    goto L_019F02;
L_019ECC:
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x62u));                  /* 0x019ECC move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0007u)); /* 0x019ED0 andi.w #$7, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_019F02;                        /* 0x019ED4 bne.b $19f02 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x04u));                  /* 0x019ED6 move.w $4(a2), d0 */
    push_long(m, r, r->d[0]);                                          /* 0x019EDA move.l d0, -(a7) */
    push_word(m, r, 0x0026u);                                          /* 0x019EDC move.w #$26, -(a7) */
    push_long(m, r, 0x019EE4u);                                        /* 0x019EE0 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x019EE4 addq.l #$6, a7 */
    r->d[0] = set_word(r->d[0], 0x009Cu);                              /* 0x019EE6 move.w #$9c, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[6])); /* 0x019EEA add.w d6, d0 */
    push_long(m, r, r->d[0]);                                          /* 0x019EEC movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0]);                    /* 0x019EF0 move.w d0, d0 */
    push_long(m, r, 0x019EF8u);                                        /* 0x019EF2 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x019EF8 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x0001u)); /* 0x019EFC addq.w #$1, d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] & 0x0001u)); /* 0x019EFE andi.w #$1, d6 */
L_019F02:
    push_long(m, r, 0x019F06u);                                        /* 0x019F02 jsr $7b8a.w */
    if (Kk_007B8A(m, r) < 0) return -1;
    push_long(m, r, 0x019F0Au);                                        /* 0x019F06 jsr $19fa0(pc) */
    if (Kk_019FA0(m, r) < 0) return -1;
    push_long(m, r, r->d[6]);                                          /* 0x019F0A movem.l d6, -(a7) */
    push_long(m, r, 0x019F12u);                                        /* 0x019F0E jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_019F12:
    r->d[6] = rd32(m, r->a[7]);                                        /* 0x019F12 movem.l (a7)+, d6 */
    r->a[7] += 4u;
    wr16(m, a2 + 0xCEu, rd16(m, a2 + 0xCCu));                          /* 0x019F16 move.w $cc(a2), $ce(a2) */
    wr16(m, a2 + 0xCCu, rd16(m, a2 + 0xCAu));                          /* 0x019F1C move.w $ca(a2), $cc(a2) */
    wr16(m, a2 + 0xCAu, rd16(m, a2 + 0xC8u));                          /* 0x019F22 move.w $c8(a2), $ca(a2) */
    wr16(m, a2 + 0xC8u, rd16(m, a2 + 0xC6u));                          /* 0x019F28 move.w $c6(a2), $c8(a2) */
    wr16(m, a2 + 0xC6u, rd16(m, a2 + 0xC4u));                          /* 0x019F2E move.w $c4(a2), $c6(a2) */
    wr16(m, a2 + 0xC4u, rd16(m, a2 + 0x04u));                          /* 0x019F34 move.w $4(a2), $c4(a2) */
    wr16(m, a2 + 0xDAu, rd16(m, a2 + 0xD8u));                          /* 0x019F3A move.w $d8(a2), $da(a2) */
    wr16(m, a2 + 0xD8u, rd16(m, a2 + 0xD6u));                          /* 0x019F40 move.w $d6(a2), $d8(a2) */
    wr16(m, a2 + 0xD6u, rd16(m, a2 + 0xD4u));                          /* 0x019F46 move.w $d4(a2), $d6(a2) */
    wr16(m, a2 + 0xD4u, rd16(m, a2 + 0xD2u));                          /* 0x019F4C move.w $d2(a2), $d4(a2) */
    wr16(m, a2 + 0xD2u, rd16(m, a2 + 0xD0u));                          /* 0x019F52 move.w $d0(a2), $d2(a2) */
    wr16(m, a2 + 0xD0u, rd16(m, a2 + 0x08u));                          /* 0x019F58..0x019F5E move.w $8(a2), $d0(a2) ; bra.w $19e88 */
    goto L_019E88;
L_019F62:
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x019F62 clr.w $5e(a2) */
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x019F66 clr.w $5c(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x019F6A clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x019F6E..0x019F72 clr.l $38(a2) ; bra.w $183d4 */
    r->pc = 0x0183D4u; return 0;
}
