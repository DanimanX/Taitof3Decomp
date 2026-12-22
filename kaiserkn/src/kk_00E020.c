/* ROM 0x00E020, 0x00E116, 0x00E20E, 0x00E27E: reaction to a hit (A2+0x58 of the table at 0x00CD98), number 0x28, the crash on the floor of
 * another one, 0x29 and 0x2A: falls and bounces; they end in reaction 0x1E or 0x1B (0x00CD80) or at the script pointer +0x78. */
#include "kk_auto.h"

/* jump into another routine, whose rts goes back to our caller (older C does not set r->pc there) */
static int tail(const f3mem_t *m, f3regs_t *r, int (*fn)(const f3mem_t *, f3regs_t *), uint32_t target)
{
    uint32_t sp = r->a[7], ret = rd32(m, sp);

    r->pc = target;
    if (fn(m, r) < 0) return -1;
    if (r->pc != 0x000A86u && r->a[7] == sp + 4u) r->pc = ret;
    return 0;
}

/* ROM 0x00E678 */
static int sKk_00E678(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if ((int16_t)rd16(m, a2 + 0x60u) >= 0) goto L_00E6C2;              /* 0x00E678..0x00E67C tst.w $60(a2) ; bpl.b $e6c2 */
    r->a[0] = 0x00E6F4u;                                               /* 0x00E67E..0x00E682 lea.l $e6f4(pc), a0 ; bra.b $e6a0 */
    return tail(m, r, Kk_00E6A0, 0x00E6A0u);
L_00E6C2:
    r->pc = rd32(m, r->a[7]);                                          /* 0x00E6C2 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_00E020(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x00E116u: goto L_00E116;
    case 0x00E20Eu: goto L_00E20E;
    case 0x00E27Eu: goto L_00E27E;
    case 0x00E048u: goto L_00E048;
    case 0x00E0FCu: goto L_00E0FC;
    case 0x00E14Cu: goto L_00E14C;
    case 0x00E18Cu: goto L_00E18C;
    case 0x00E20Cu: goto L_00E20C;
    case 0x00E222u: goto L_00E222;
    case 0x00E26Eu: goto L_00E26E;
    case 0x00E2B6u: goto L_00E2B6;
    default: goto L_00E020;
    }
L_00E020:
    wr32(m, a2 + 0x34u, 0x80000u);                                     /* 0x00E020 move.l #$80000, $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x00E028 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x00E02C clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x00E030 clr.l $40(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0x7Fu));         /* 0x00E034 bclr.b #$7, $3(a2) */
    if (rd8(m, r->a[5] + 0x3C25u) == 0u) goto L_00E04A;                /* 0x00E03A..0x00E03E tst.b $3c25(a5) ; beq.b $e04a */
    push_word(m, r, 0x0001u);                                          /* 0x00E040 move.w #$1, -(a7) */
    push_long(m, r, 0x00E048u);                                        /* 0x00E044 jsr $a86.w (yield) */
    r->pc = 0x000A86u;
    return 0;
L_00E048:
    r->a[7] += 0x2u;                                                   /* 0x00E048 addq.l #$2, a7 */
L_00E04A:
    if ((int16_t)rd16(m, a2 + 0x60u) >= 0) goto L_00E07A;              /* 0x00E04A..0x00E04E tst.w $60(a2) ; bpl.b $e07a */
    if (rd8(m, r->a[5] + 0x139Au) != 0u) goto L_00E070;                /* 0x00E050..0x00E054 tst.b $139a(a5) ; bne.b $e070 */
    wr16(m, a2 + 0x64u, 0x001Eu);                                      /* 0x00E056 move.w #$1e, $64(a2) */
    wr16(m, rd32(m, a2 + 0x6Cu) + 0x64u, 0x001Eu);                     /* 0x00E05C move.w #$1e, ([$6c, a2], $64) */
    r->a[0] = rd32(m, rd32(m, a2 + 0x6Cu) + 0xAAu);                    /* 0x00E066 movea.l ([$6c, a2], $aa), a0 */
    wr16(m, r->a[0], 0u);                                              /* 0x00E06E clr.w (a0) */
L_00E070:
    wr8(m, r->a[5] + 0x139Au, 0xFFu);                                  /* 0x00E070 st.b $139a(a5) */
    wr16(m, r->a[5] + 0x13A8u, 0x0200u);                               /* 0x00E074 move.w #$200, $13a8(a5) */
L_00E07A:
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xFCu));         /* 0x00E07A andi.b #$fc, $1(a2) */
    wr32(m, a2 + 0x7Cu, 0u);                                           /* 0x00E080 clr.l $7c(a2) */
    wr32(m, a2 + 0x80u, 0u);                                           /* 0x00E084 clr.l $80(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x00E088 clr.w $62(a2) */
    wr16(m, a2 + 0xB6u, 0u);                                           /* 0x00E08C clr.w $b6(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x22u));                          /* 0x00E090 move.w $22(a2), $1e(a2) */
    wr32(m, r->a[5] + 0x615Au, 0x80000u);                              /* 0x00E096 move.l #$80000, $615a(a5) */
    r->d[7] = 0x0u;                                                    /* 0x00E09E moveq #$0, d7 */
    if ((rd8(m, a2 + 0x84u) & 0x01u) != 0u) goto L_00E0CE;             /* 0x00E0A0..0x00E0A6 btst.b #$0, $84(a2) ; bne.b $e0ce */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x00E0A8..0x00E0AC neg.l $34(a2) ; bra.b $e0ce */
    goto L_00E0CE;
L_00E0AE:
    if (rd32(m, a2 + 0x08u) == 0u) goto L_00E0FE;                      /* 0x00E0AE..0x00E0B2 tst.l $8(a2) ; beq.b $e0fe */
    if (rd32(m, a2 + 0x40u) != 0u) goto L_00E0E6;                      /* 0x00E0B4..0x00E0B8 tst.l $40(a2) ; bne.b $e0e6 */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_00E0CE;                  /* 0x00E0BA..0x00E0BE tst.b $6(a4) ; beq.b $e0ce */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x00E0C0 clr.l $34(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFE000u);                                  /* 0x00E0C4..0x00E0CC move.l #$ffffe000, $40(a2) ; bra.b $e0e6 */
    goto L_00E0E6;
L_00E0CE:
    if ((uint16_t)r->d[7] != 0u) goto L_00E0E6;                        /* 0x00E0CE..0x00E0D0 tst.w d7 ; bne.b $e0e6 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x01u);            /* 0x00E0D2 move.b $1(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x03u); /* 0x00E0D6 andi.b #$3, d0 */
    if ((uint8_t)r->d[0] == 0u) goto L_00E0E6;                         /* 0x00E0DA beq.b $e0e6 */
    r->a[4] += 0x10u;                                                  /* 0x00E0DC lea.l $10(a4), a4 */
    push_long(m, r, 0x00E0E4u);                                        /* 0x00E0E0 jsr $e690(pc) */
    if (Kk_00E690(m, r) < 0) return -1;
    r->d[7] = 0xFFFFFFFFu;                                             /* 0x00E0E4 moveq #$ff, d7 */
L_00E0E6:
    if (rd8(m, r->a[5] + 0x139Au) == 0u) goto L_00E0F8;                /* 0x00E0E6..0x00E0EA tst.b $139a(a5) ; beq.b $e0f8 */
    if (rd16(m, a2 + 0x62u) != 0x0006u) goto L_00E0F8;                 /* 0x00E0EC..0x00E0F2 cmpi.w #$6, $62(a2) ; bne.b $e0f8 */
    push_long(m, r, 0x00E0F8u);                                        /* 0x00E0F4 jsr $e678(pc) */
    if (sKk_00E678(m, r) < 0) return -1;
L_00E0F8:
    push_long(m, r, 0x00E0FCu);                                        /* 0x00E0F8 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_00E0FC:
    goto L_00E0AE;                                                     /* 0x00E0FC bra.b $e0ae */
L_00E0FE:
    wr32(m, r->a[5] + 0x615Au, 0x30000u);                              /* 0x00E0FE move.l #$30000, $615a(a5) */
    wr32(m, a2 + 0x40u, 0xFFFFC000u);                                  /* 0x00E106 move.l #$ffffc000, $40(a2) */
    r->d[0] = set_word(r->d[0], 0x001Eu);                              /* 0x00E10E..0x00E112 move.w #$1e, d0 ; bra.w $cd80 */
    r->pc = 0x00CD80u; return 0;
L_00E116:
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xFBu));         /* 0x00E116 bclr.b #$2, $1(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x00E11C clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x00E120 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0xFFFD8000u);                                  /* 0x00E124 move.l #$fffd8000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFC000u);                                  /* 0x00E12C move.l #$ffffc000, $40(a2) */
    wr16(m, a2 + 0x1Eu, 0u);                                           /* 0x00E134 clr.w $1e(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0x7Fu));         /* 0x00E138 bclr.b #$7, $3(a2) */
    if (rd8(m, r->a[5] + 0x3C25u) == 0u) goto L_00E14E;                /* 0x00E13E..0x00E142 tst.b $3c25(a5) ; beq.b $e14e */
    push_word(m, r, 0x0001u);                                          /* 0x00E144 move.w #$1, -(a7) */
    push_long(m, r, 0x00E14Cu);                                        /* 0x00E148 jsr $a86.w (yield) */
    r->pc = 0x000A86u;
    return 0;
L_00E14C:
    r->a[7] += 0x2u;                                                   /* 0x00E14C addq.l #$2, a7 */
L_00E14E:
    if ((int16_t)rd16(m, a2 + 0x60u) >= 0) goto L_00E15E;              /* 0x00E14E..0x00E152 tst.w $60(a2) ; bpl.b $e15e */
    wr8(m, r->a[5] + 0x139Au, 0xFFu);                                  /* 0x00E154 st.b $139a(a5) */
    wr16(m, r->a[5] + 0x13A8u, 0x0200u);                               /* 0x00E158 move.w #$200, $13a8(a5) */
L_00E15E:
    wr32(m, a2 + 0x7Cu, 0u);                                           /* 0x00E15E clr.l $7c(a2) */
    wr32(m, a2 + 0x80u, 0u);                                           /* 0x00E162 clr.l $80(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x00E166 clr.w $62(a2) */
    wr16(m, a2 + 0xB6u, 0u);                                           /* 0x00E16A clr.w $b6(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x22u));                          /* 0x00E16E move.w $22(a2), $1e(a2) */
    r->d[7] = 0x0u;                                                    /* 0x00E174 moveq #$0, d7 */
    if ((rd8(m, a2 + 0x84u) & 0x01u) != 0u) goto L_00E182;             /* 0x00E176..0x00E17C btst.b #$0, $84(a2) ; bne.b $e182 */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x00E17E neg.l $34(a2) */
L_00E182:
    if (rd32(m, a2 + 0x08u) == 0u) goto L_00E18E;                      /* 0x00E182..0x00E186 tst.l $8(a2) ; beq.b $e18e */
    push_long(m, r, 0x00E18Cu);                                        /* 0x00E188 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_00E18C:
    goto L_00E182;                                                     /* 0x00E18C bra.b $e182 */
L_00E18E:
    r->a[4] += 0x10u;                                                  /* 0x00E18E lea.l $10(a4), a4 */
    wr16(m, a2 + 0x08u, (uint16_t)(rd16(m, a2 + 0x08u) + 0x0001u));    /* 0x00E192 addq.w #$1, $8(a2) */
    wr32(m, a2 + 0x3Cu, 0x20000u);                                     /* 0x00E196 move.l #$20000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFC000u);                                  /* 0x00E19E move.l #$ffffc000, $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x00E1A6 clr.w $62(a2) */
L_00E1AA:
    if (rd16(m, a2 + 0x5Eu) == 0u) goto L_00E1B8;                      /* 0x00E1AA..0x00E1AE tst.w $5e(a2) ; beq.b $e1b8 */
    r->d[0] = set_word(r->d[0], 0x001Bu);                              /* 0x00E1B0..0x00E1B4 move.w #$1b, d0 ; bra.w $cd80 */
    r->pc = 0x00CD80u; return 0;
L_00E1B8:
    if (rd32(m, a2 + 0x40u) == 0u) goto L_00E208;                      /* 0x00E1B8..0x00E1BC tst.l $40(a2) ; beq.b $e208 */
    if (rd32(m, a2 + 0x08u) != 0u) goto L_00E208;                      /* 0x00E1BE..0x00E1C2 tst.l $8(a2) ; bne.b $e208 */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x00E1C4 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x00E1C8 clr.l $40(a2) */
    r->a[4] += 0x10u;                                                  /* 0x00E1CC lea.l $10(a4), a4 */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x00E1D0 clr.w $62(a2) */
    push_long(m, r, 0x00E1D8u);                                        /* 0x00E1D4 jsr $e690(pc) */
    if (Kk_00E690(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x04u));                  /* 0x00E1D8 move.w $4(a2), d0 */
    push_long(m, r, r->d[0]);                                          /* 0x00E1DC move.l d0, -(a7) */
    push_word(m, r, 0x0026u);                                          /* 0x00E1DE move.w #$26, -(a7) */
    push_long(m, r, 0x00E1E6u);                                        /* 0x00E1E2 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x00E1E6 addq.l #$6, a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0020u)); /* 0x00E1E8 addi.w #$20, d0 */
    push_long(m, r, r->d[0]);                                          /* 0x00E1EC move.l d0, -(a7) */
    push_word(m, r, 0x0026u);                                          /* 0x00E1EE move.w #$26, -(a7) */
    push_long(m, r, 0x00E1F6u);                                        /* 0x00E1F2 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x00E1F6 addq.l #$6, a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0040u)); /* 0x00E1F8 subi.w #$40, d0 */
    push_long(m, r, r->d[0]);                                          /* 0x00E1FC move.l d0, -(a7) */
    push_word(m, r, 0x0026u);                                          /* 0x00E1FE move.w #$26, -(a7) */
    push_long(m, r, 0x00E206u);                                        /* 0x00E202 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x00E206 addq.l #$6, a7 */
L_00E208:
    push_long(m, r, 0x00E20Cu);                                        /* 0x00E208 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_00E20C:
    goto L_00E1AA;                                                     /* 0x00E20C bra.b $e1aa */
L_00E20E:
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0x7Fu));         /* 0x00E20E bclr.b #$7, $3(a2) */
    if (rd8(m, r->a[5] + 0x3C25u) == 0u) goto L_00E224;                /* 0x00E214..0x00E218 tst.b $3c25(a5) ; beq.b $e224 */
    push_word(m, r, 0x0001u);                                          /* 0x00E21A move.w #$1, -(a7) */
    push_long(m, r, 0x00E222u);                                        /* 0x00E21E jsr $a86.w (yield) */
    r->pc = 0x000A86u;
    return 0;
L_00E222:
    r->a[7] += 0x2u;                                                   /* 0x00E222 addq.l #$2, a7 */
L_00E224:
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x00E224 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x00E228 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0xE0000u);                                     /* 0x00E22C move.l #$e0000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFC000u);                                  /* 0x00E234 move.l #$ffffc000, $40(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x00E23C move.w $20(a2), $1e(a2) */
    wr32(m, a2 + 0x7Cu, 0u);                                           /* 0x00E242 clr.l $7c(a2) */
    wr32(m, a2 + 0x80u, 0u);                                           /* 0x00E246 clr.l $80(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x00E24A clr.w $62(a2) */
    wr16(m, a2 + 0xB6u, 0u);                                           /* 0x00E24E clr.w $b6(a2) */
    if ((int32_t)rd32(m, a2 + 0x08u) >= 0x10000) goto L_00E264;        /* 0x00E252..0x00E25A cmpi.l #$10000, $8(a2) ; bge.b $e264 */
    wr32(m, a2 + 0x08u, 0x10000u);                                     /* 0x00E25C move.l #$10000, $8(a2) */
L_00E264:
    if ((int32_t)rd32(m, a2 + 0x08u) <= 0) goto L_00E270;              /* 0x00E264..0x00E268 tst.l $8(a2) ; ble.b $e270 */
    push_long(m, r, 0x00E26Eu);                                        /* 0x00E26A jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_00E26E:
    goto L_00E264;                                                     /* 0x00E26E bra.b $e264 */
L_00E270:
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xF7u));         /* 0x00E270 bclr.b #$3, $3(a2) */
    r->d[0] = set_word(r->d[0], 0x001Eu);                              /* 0x00E276..0x00E27A move.w #$1e, d0 ; bra.w $cd80 */
    r->pc = 0x00CD80u; return 0;
L_00E27E:
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0x7Fu));         /* 0x00E27E bclr.b #$7, $3(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, rd32(m, a2 + 0x6Cu) + 0x08u)); /* 0x00E284 move.w ([$6c, a2], $8), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0010u)); /* 0x00E28C addi.w #$10, d0 */
    wr16(m, a2 + 0x08u, (uint16_t)r->d[0]);                            /* 0x00E290 move.w d0, $8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x00E294 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x00E298 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x00E29C clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x00E2A0 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x00E2A4 clr.w $62(a2) */
    push_long(m, r, 0x00E2ACu);                                        /* 0x00E2A8 jsr $e754(pc) */
    if (Kk_00E754(m, r) < 0) return -1;
L_00E2AC:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_00E2B8;                      /* 0x00E2AC..0x00E2B0 tst.w $5e(a2) ; bne.b $e2b8 */
    push_long(m, r, 0x00E2B6u);                                        /* 0x00E2B2 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_00E2B6:
    goto L_00E2AC;                                                     /* 0x00E2B6 bra.b $e2ac */
L_00E2B8:
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x00E2B8 clr.w $5e(a2) */
    wr16(m, a2 + 0xA6u, 0x0014u);                                      /* 0x00E2BC move.w #$14, $a6(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                                     /* 0x00E2C2 movea.l $78(a2), a0 */
    r->pc = r->a[0];                                                   /* 0x00E2C6 jmp (a0) */
    return 0;
}
