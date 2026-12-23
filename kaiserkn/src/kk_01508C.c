/* ROM 0x01508C: fighter move code reached through the jump table at 0x013AA6: 0x01508C (animation 0x61/0x63/0x62,
 * sound 0x1D/0x88/0xC1/0x89). */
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

int Kk_01508C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x015152u: goto L_015152;
    case 0x0151FCu: goto L_0151FC;
    case 0x0152FEu: goto L_0152FE;
    case 0x015388u: goto L_015388;
    default: goto L_01508C;
    }
L_01508C:
    wr16(m, a2 + 0x5Au, 0x0061u);                                      /* 0x01508C move.w #$61, $5a(a2) */
    push_long(m, r, 0x015096u);                                        /* 0x015092 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    if (play_sound(m, r, 0x1Du, 0x0150A4u) < 0) return -1;             /* 0x015096..0x0150A4 jsr $7c16.l, sound 0x1D */
    if (play_sound(m, r, 0x88u, 0x0150B6u) < 0) return -1;             /* 0x0150A8..0x0150B6 jsr $7c16.l, sound 0x88 */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x0150BA clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x0150BE clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x0150C2 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x0150C6 clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0004u);                                      /* 0x0150CA move.w #$4, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x0150D0 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                           /* 0x0150D4 clr.w $9a(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x0150D8 clr.w $54(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x0150DC move.w #$b, $10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x22u));                          /* 0x0150E2 move.w $22(a2), $1e(a2) */
    push_long(m, r, 0x0150ECu);                                        /* 0x0150E8 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    wr16(m, a2 + 0x6Au, 0x00C4u);                                      /* 0x0150EC move.w #$c4, $6a(a2) */
    r->a[1] = 0x015058u;                                               /* 0x0150F2 lea.l $15058(pc), a1 */
L_0150F6:
    if (rd8(m, r->a[4] + 0x06u) != 0u) goto L_015158;                  /* 0x0150F6..0x0150FA tst.b $6(a4) ; bne.b $15158 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x0Cu);            /* 0x0150FC move.b $c(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x01u); /* 0x015100 andi.b #$1, d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)r->d[0];              /* 0x015104 move.b d0, d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] << 1); /* 0x015106 lsl.b #$1, d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] | (uint8_t)r->d[1]); /* 0x015108 or.b d1, d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a2 + 0x01u);            /* 0x01510A move.b $1(a2), d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] & 0x03u); /* 0x01510E andi.b #$3, d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] ^ (uint8_t)r->d[1]); /* 0x015112 eor.b d1, d0 */
    if ((uint8_t)r->d[0] == 0x02u) goto L_015158;                      /* 0x015114..0x015118 cmpi.b #$2, d0 ; beq.w $15158 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x62u));                  /* 0x01511C move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + (uint32_t)((int32_t)(int16_t)r->d[0] * 2))); /* 0x015120 move.w (a1, d0.w * 2), d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_01514A;                        /* 0x015124 beq.b $1514a */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x16u))); /* 0x015126 add.w $16(a2), d0 */
    r->a[3] = rd32(m, a2 + 0xAAu);                                     /* 0x01512A movea.l $aa(a2), a3 */
    r->a[3] += (uint32_t)(int32_t)(int16_t)0x000Au;                    /* 0x01512E adda.w #$a, a3 */
    wr16(m, r->a[3], (uint16_t)r->d[0]); r->a[3] += 2u;                /* 0x015132 move.w d0, (a3)+ */
    wr16(m, r->a[3], 0x0000u); r->a[3] += 2u;                          /* 0x015134 move.w #$0, (a3)+ */
    wr16(m, r->a[3], 0x0000u); r->a[3] += 2u;                          /* 0x015138 move.w #$0, (a3)+ */
    wr16(m, r->a[3], rd16(m, a2 + 0x10u)); r->a[3] += 2u;              /* 0x01513C move.w $10(a2), (a3)+ */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x12u));                  /* 0x015140 move.w $12(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | rd16(m, a2 + 0x0Cu))); /* 0x015144 or.w $c(a2), d0 */
    wr16(m, r->a[3], (uint16_t)r->d[0]); r->a[3] += 2u;                /* 0x015148 move.w d0, (a3)+ */
L_01514A:
    push_long(m, r, r->a[1]);                                          /* 0x01514A movem.l a1, -(a7) */
    push_long(m, r, 0x015152u);                                        /* 0x01514E jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_015152:
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x015152 movem.l (a7)+, a1 */
    r->a[7] += 4u;
    goto L_0150F6;                                                     /* 0x015156 bra.b $150f6 */
L_015158:
    wr32(m, a2 + 0x34u, 0x60000u);                                     /* 0x015158 move.l #$60000, $34(a2) */
    r->d[7] = set_word(r->d[7], 0x005Au);                              /* 0x015160 move.w #$5a, d7 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_015170;             /* 0x015164..0x01516A btst.b #$0, $c(a2) ; beq.b $15170 */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x01516C neg.l $34(a2) */
L_015170:
    if (rd16(m, a2 + 0x54u) != 0u) goto L_015200;                      /* 0x015170..0x015174 tst.w $54(a2) ; bne.w $15200 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 0x0001u)); /* 0x015178 subq.w #$1, d7 */
    if ((int16_t)(uint16_t)r->d[7] < 0) goto L_01530C;                 /* 0x01517A bmi.w $1530c */
    if (rd8(m, r->a[5] + 0x6175u) != 0u) goto L_01530C;                /* 0x01517E..0x015182 tst.b $6175(a5) ; bne.w $1530c */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x0Cu);            /* 0x015186 move.b $c(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x01u); /* 0x01518A andi.b #$1, d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)r->d[0];              /* 0x01518E move.b d0, d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] << 1); /* 0x015190 lsl.b #$1, d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] | (uint8_t)r->d[1]); /* 0x015192 or.b d1, d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a2 + 0x01u);            /* 0x015194 move.b $1(a2), d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] & 0x03u); /* 0x015198 andi.b #$3, d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] ^ (uint8_t)r->d[1]); /* 0x01519C eor.b d1, d0 */
    if ((uint8_t)r->d[0] == 0x02u) goto L_01530C;                      /* 0x01519E..0x0151A2 cmpi.b #$2, d0 ; beq.w $1530c */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x62u));                  /* 0x0151A6 move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0007u)); /* 0x0151AA andi.w #$7, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_0151C0;                        /* 0x0151AE bne.b $151c0 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x04u));                  /* 0x0151B0 move.w $4(a2), d0 */
    push_long(m, r, r->d[0]);                                          /* 0x0151B4 move.l d0, -(a7) */
    push_word(m, r, 0x0026u);                                          /* 0x0151B6 move.w #$26, -(a7) */
    push_long(m, r, 0x0151BEu);                                        /* 0x0151BA jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x0151BE addq.l #$6, a7 */
L_0151C0:
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x62u));                  /* 0x0151C0 move.w $62(a2), d0 */
    if ((r->d[0] & 0x01u) != 0u) goto L_0151F8;                        /* 0x0151C4..0x0151C8 btst.b #$0, d0 ; bne.b $151f8 */
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)(uint16_t)r->d[0] >> 1)); /* 0x0151CA asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0001u)); /* 0x0151CC andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x16u))); /* 0x0151D0 add.w $16(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0126u)); /* 0x0151D4 addi.w #$126, d0 */
    r->a[3] = rd32(m, a2 + 0xAAu);                                     /* 0x0151D8 movea.l $aa(a2), a3 */
    r->a[3] += (uint32_t)(int32_t)(int16_t)0x000Au;                    /* 0x0151DC adda.w #$a, a3 */
    wr16(m, r->a[3], (uint16_t)r->d[0]); r->a[3] += 2u;                /* 0x0151E0 move.w d0, (a3)+ */
    wr16(m, r->a[3], 0x0000u); r->a[3] += 2u;                          /* 0x0151E2 move.w #$0, (a3)+ */
    wr16(m, r->a[3], 0x0000u); r->a[3] += 2u;                          /* 0x0151E6 move.w #$0, (a3)+ */
    wr16(m, r->a[3], rd16(m, a2 + 0x10u)); r->a[3] += 2u;              /* 0x0151EA move.w $10(a2), (a3)+ */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x12u));                  /* 0x0151EE move.w $12(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | rd16(m, a2 + 0x0Cu))); /* 0x0151F2 or.w $c(a2), d0 */
    wr16(m, r->a[3], (uint16_t)r->d[0]); r->a[3] += 2u;                /* 0x0151F6 move.w d0, (a3)+ */
L_0151F8:
    push_long(m, r, 0x0151FCu);                                        /* 0x0151F8 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_0151FC:
    goto L_015170;                                                     /* 0x0151FC bra.w $15170 */
L_015200:
    if ((rd8(m, rd32(m, a2 + 0x6Cu)) & 0x10u) != 0u) goto L_015316;    /* 0x015200..0x01520A btst.b #$4, ([$6c, a2]) ; bne.w $15316 */
    r->d[0] = 0x0u;                                                    /* 0x01520E moveq #$0, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a2 + 0x04u));                  /* 0x015210 move.w $4(a2), d1 */
    push_long(m, r, 0x01521Au);                                        /* 0x015214 jsr $4d7d6.l */
    if (spark(m, r) < 0) return -1;
    push_long(m, r, a2);                                               /* 0x01521A move.l a2, -(a7) */
    push_word(m, r, 0x0023u);                                          /* 0x01521C move.w #$23, -(a7) */
    push_long(m, r, 0x015224u);                                        /* 0x015220 jsr $c3e.w */
    if (Kk_000C3E(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x015224 addq.l #$6, a7 */
    if (play_sound(m, r, 0xC1u, 0x015234u) < 0) return -1;             /* 0x015226..0x015234 jsr $7c16.l, sound 0xC1 */
    if (play_sound(m, r, 0x89u, 0x015246u) < 0) return -1;             /* 0x015238..0x015246 jsr $7c16.l, sound 0x89 */
    wr16(m, a2 + 0x5Au, 0x0063u);                                      /* 0x01524A move.w #$63, $5a(a2) */
    push_long(m, r, 0x015254u);                                        /* 0x015250 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x015254 clr.w $5e(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x015258 clr.w $54(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01525C clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x015260 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0x80000u);                                     /* 0x015264 move.l #$80000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFD000u);                                  /* 0x01526C move.l #$ffffd000, $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0002u);                                      /* 0x015274 move.w #$2, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01527A clr.w $62(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x01527E move.w $20(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                      /* 0x015284 move.w #$30, $a8(a2) */
    wr16(m, a2 + 0x6Au, 0x00C4u);                                      /* 0x01528A..0x015290 move.w #$c4, $6a(a2) ; bra.b $152ac */
    goto L_0152AC;
L_015292:
    if ((int32_t)rd32(m, a2 + 0x08u) <= 0) goto L_015300;              /* 0x015292..0x015296 tst.l $8(a2) ; ble.w $15300 */
    if (rd16(m, r->a[5] + 0x13A8u) != 0u) goto L_0152AC;               /* 0x01529A..0x01529E tst.w $13a8(a5) ; bne.b $152ac */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_0152AC;                  /* 0x0152A0..0x0152A4 tst.b $6(a4) ; beq.b $152ac */
    wr16(m, r->a[5] + 0x13A8u, 0x0028u);                               /* 0x0152A6 move.w #$28, $13a8(a5) */
L_0152AC:
    if (rd32(m, r->a[4] + 0x0Cu) == 0u) goto L_0152FA;                 /* 0x0152AC..0x0152B0 tst.l $c(a4) ; beq.b $152fa */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x62u));                  /* 0x0152B2 move.w $62(a2), d0 */
    if ((r->d[0] & 0x01u) != 0u) goto L_0152FA;                        /* 0x0152B6..0x0152BA btst.b #$0, d0 ; bne.b $152fa */
    if ((int16_t)(uint16_t)r->d[0] > 0x1) goto L_0152CC;               /* 0x0152BC..0x0152C0 cmpi.w #$1, d0 ; bgt.b $152cc */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x16u));                  /* 0x0152C2 move.w $16(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0128u)); /* 0x0152C6..0x0152CA addi.w #$128, d0 ; bra.b $152da */
    goto L_0152DA;
L_0152CC:
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)(uint16_t)r->d[0] >> 1)); /* 0x0152CC asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0001u)); /* 0x0152CE andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x16u))); /* 0x0152D2 add.w $16(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0129u)); /* 0x0152D6 addi.w #$129, d0 */
L_0152DA:
    r->a[3] = rd32(m, a2 + 0xAAu);                                     /* 0x0152DA movea.l $aa(a2), a3 */
    r->a[3] += (uint32_t)(int32_t)(int16_t)0x000Au;                    /* 0x0152DE adda.w #$a, a3 */
    wr16(m, r->a[3], (uint16_t)r->d[0]); r->a[3] += 2u;                /* 0x0152E2 move.w d0, (a3)+ */
    wr16(m, r->a[3], 0x0000u); r->a[3] += 2u;                          /* 0x0152E4 move.w #$0, (a3)+ */
    wr16(m, r->a[3], 0x0000u); r->a[3] += 2u;                          /* 0x0152E8 move.w #$0, (a3)+ */
    wr16(m, r->a[3], rd16(m, a2 + 0x10u)); r->a[3] += 2u;              /* 0x0152EC move.w $10(a2), (a3)+ */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x12u));                  /* 0x0152F0 move.w $12(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | rd16(m, a2 + 0x0Cu))); /* 0x0152F4 or.w $c(a2), d0 */
    wr16(m, r->a[3], (uint16_t)r->d[0]); r->a[3] += 2u;                /* 0x0152F8 move.w d0, (a3)+ */
L_0152FA:
    push_long(m, r, 0x0152FEu);                                        /* 0x0152FA jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_0152FE:
    goto L_015292;                                                     /* 0x0152FE bra.b $15292 */
L_015300:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x015300 clr.w $5c(a2) */
    wr16(m, a2 + 0xA8u, 0u);                                           /* 0x015304..0x015308 clr.w $a8(a2) ; jmp $5a74.w */
    r->pc = 0x005A74u; return 0;
L_01530C:
    wr32(m, a2 + 0x38u, 0xFFFFC000u);                                  /* 0x01530C..0x015314 move.l #$ffffc000, $38(a2) ; bra.b $1531e */
    goto L_01531E;
L_015316:
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x015316 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01531A clr.l $38(a2) */
L_01531E:
    wr16(m, a2 + 0x5Au, 0x0062u);                                      /* 0x01531E move.w #$62, $5a(a2) */
    push_long(m, r, 0x015328u);                                        /* 0x015324 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x015328 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                           /* 0x01532C clr.w $9a(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x015330 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x015336 move.w $20(a2), $1e(a2) */
    r->a[1] = 0x015058u;                                               /* 0x01533C lea.l $15058(pc), a1 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_01534C;             /* 0x015340..0x015346 btst.b #$0, $c(a2) ; beq.b $1534c */
    wr32(m, a2 + 0x38u, 0u - rd32(m, a2 + 0x38u));                     /* 0x015348 neg.l $38(a2) */
L_01534C:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_01538E;                      /* 0x01534C..0x015350 tst.w $5e(a2) ; bne.b $1538e */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x62u));                  /* 0x015352 move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + (uint32_t)((int32_t)(int16_t)r->d[0] * 2))); /* 0x015356 move.w (a1, d0.w * 2), d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_015380;                        /* 0x01535A beq.b $15380 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x16u))); /* 0x01535C add.w $16(a2), d0 */
    r->a[3] = rd32(m, a2 + 0xAAu);                                     /* 0x015360 movea.l $aa(a2), a3 */
    r->a[3] += (uint32_t)(int32_t)(int16_t)0x000Au;                    /* 0x015364 adda.w #$a, a3 */
    wr16(m, r->a[3], (uint16_t)r->d[0]); r->a[3] += 2u;                /* 0x015368 move.w d0, (a3)+ */
    wr16(m, r->a[3], 0x0000u); r->a[3] += 2u;                          /* 0x01536A move.w #$0, (a3)+ */
    wr16(m, r->a[3], 0x0000u); r->a[3] += 2u;                          /* 0x01536E move.w #$0, (a3)+ */
    wr16(m, r->a[3], rd16(m, a2 + 0x10u)); r->a[3] += 2u;              /* 0x015372 move.w $10(a2), (a3)+ */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x12u));                  /* 0x015376 move.w $12(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | rd16(m, a2 + 0x0Cu))); /* 0x01537A or.w $c(a2), d0 */
    wr16(m, r->a[3], (uint16_t)r->d[0]); r->a[3] += 2u;                /* 0x01537E move.w d0, (a3)+ */
L_015380:
    push_long(m, r, r->a[1]);                                          /* 0x015380 movem.l a1, -(a7) */
    push_long(m, r, 0x015388u);                                        /* 0x015384 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_015388:
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x015388 movem.l (a7)+, a1 */
    r->a[7] += 4u;
    goto L_01534C;                                                     /* 0x01538C bra.b $1534c */
L_01538E:
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01538E clr.w $5e(a2) */
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x015392..0x015396 clr.w $5c(a2) ; bra.w $13a98 */
    r->pc = 0x013A98u; return 0;
}
