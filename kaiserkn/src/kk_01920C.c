/* ROM 0x01920C: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x0183E2: 0x0192A8 (move 2E), 0x0192B0 (move 2F), 0x0192B8 (move 30), 0x0192C0 (move 31), 0x0192C8 (move 32); other entries
 * 0x01920C, 0x01925A. */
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

int Kk_01920C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01925Au: goto L_01925A;
    case 0x0192A8u: goto L_0192A8;
    case 0x0192B0u: goto L_0192B0;
    case 0x0192B8u: goto L_0192B8;
    case 0x0192C0u: goto L_0192C0;
    case 0x0192C8u: goto L_0192C8;
    case 0x0193DCu: goto L_0193DC;
    case 0x0194B0u: goto L_0194B0;
    default: goto L_01920C;
    }
L_01920C:
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x08u));         /* 0x01920C bset.b #$3, $3(a2) */
    wr16(m, r->a[3] + 0x0Cu, rd16(m, a2 + 0x0Cu));                     /* 0x019212 move.w $c(a2), $c(a3) */
    wr16(m, r->a[3] + 0x0Cu, (uint16_t)(rd16(m, r->a[3] + 0x0Cu) ^ 0x0100u)); /* 0x019218 eori.w #$100, $c(a3) */
    wr16(m, r->a[3] + 0x1Au, 0x0010u);                                 /* 0x01921E move.w #$10, $1a(a3) */
    wr16(m, a2 + 0x5Au, 0x004Bu);                                      /* 0x019224 move.w #$4b, $5a(a2) */
    wr16(m, r->a[3] + 0x5Au, 0u);                                      /* 0x01922A clr.w $5a(a3) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01922E move.w #$b, $10(a2) */
    wr16(m, r->a[3] + 0x10u, 0x000Au);                                 /* 0x019234 move.w #$a, $10(a3) */
    wr16(m, a2 + 0xB0u, 0xFFD0u);                                      /* 0x01923A move.w #$ffd0, $b0(a2) */
    wr16(m, a2 + 0xB2u, 0x0034u);                                      /* 0x019240 move.w #$34, $b2(a2) */
    wr16(m, a2 + 0xB4u, 0x000Eu);                                      /* 0x019246 move.w #$e, $b4(a2) */
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x01924C clr.l $b8(a2) */
    wr16(m, a2 + 0xBEu, 0x00CFu);                                      /* 0x019250..0x019256 move.w #$cf, $be(a2) ; jmp $6150.w */
    r->pc = 0x006150u; return 0;
L_01925A:
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x08u));         /* 0x01925A bset.b #$3, $3(a2) */
    wr16(m, r->a[3] + 0x0Cu, rd16(m, a2 + 0x0Cu));                     /* 0x019260 move.w $c(a2), $c(a3) */
    wr16(m, r->a[3] + 0x0Cu, (uint16_t)(rd16(m, r->a[3] + 0x0Cu) ^ 0x0100u)); /* 0x019266 eori.w #$100, $c(a3) */
    wr16(m, r->a[3] + 0x1Au, 0x0010u);                                 /* 0x01926C move.w #$10, $1a(a3) */
    wr16(m, a2 + 0x5Au, 0x004Cu);                                      /* 0x019272 move.w #$4c, $5a(a2) */
    wr16(m, r->a[3] + 0x5Au, 0u);                                      /* 0x019278 clr.w $5a(a3) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01927C move.w #$b, $10(a2) */
    wr16(m, r->a[3] + 0x10u, 0x000Au);                                 /* 0x019282 move.w #$a, $10(a3) */
    wr16(m, a2 + 0xB0u, 0xFFD0u);                                      /* 0x019288 move.w #$ffd0, $b0(a2) */
    wr16(m, a2 + 0xB2u, 0x0034u);                                      /* 0x01928E move.w #$34, $b2(a2) */
    wr16(m, a2 + 0xB4u, 0x000Eu);                                      /* 0x019294 move.w #$e, $b4(a2) */
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x01929A clr.l $b8(a2) */
    wr16(m, a2 + 0xBEu, 0x00D8u);                                      /* 0x01929E..0x0192A4 move.w #$d8, $be(a2) ; jmp $6150.w */
    r->pc = 0x006150u; return 0;
L_0192A8:
    wr16(m, a2 + 0x5Au, 0x004Du);                                      /* 0x0192A8..0x0192AE move.w #$4d, $5a(a2) ; bra.b $192ce */
    goto L_0192CE;
L_0192B0:
    wr16(m, a2 + 0x5Au, 0x004Eu);                                      /* 0x0192B0..0x0192B6 move.w #$4e, $5a(a2) ; bra.b $192ce */
    goto L_0192CE;
L_0192B8:
    wr16(m, a2 + 0x5Au, 0x004Fu);                                      /* 0x0192B8..0x0192BE move.w #$4f, $5a(a2) ; bra.b $192ce */
    goto L_0192CE;
L_0192C0:
    wr16(m, a2 + 0x5Au, 0x0050u);                                      /* 0x0192C0..0x0192C6 move.w #$50, $5a(a2) ; bra.b $192ce */
    goto L_0192CE;
L_0192C8:
    wr16(m, a2 + 0x5Au, 0x0051u);                                      /* 0x0192C8 move.w #$51, $5a(a2) */
L_0192CE:
    push_long(m, r, 0x0192D2u);                                        /* 0x0192CE jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    if (play_sound(m, r, 0x52u, 0x0192E0u) < 0) return -1;             /* 0x0192D2..0x0192E0 jsr $7c16.l, sound 0x52 */
    wr32(m, a2 + 0x34u, 0x60000u);                                     /* 0x0192E4 move.l #$60000, $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x0192EC clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x0192F0 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x0192F4 clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0004u);                                      /* 0x0192F8 move.w #$4, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x0192FE clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                           /* 0x019302 clr.w $9a(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x019306 clr.w $54(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01930A move.w #$b, $10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x22u));                          /* 0x019310 move.w $22(a2), $1e(a2) */
    push_long(m, r, 0x01931Au);                                        /* 0x019316 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    wr16(m, a2 + 0x6Au, 0x00C4u);                                      /* 0x01931A move.w #$c4, $6a(a2) */
    r->d[6] = 0x0u;                                                    /* 0x019320 moveq #$0, d6 */
    r->d[7] = 0x0u;                                                    /* 0x019322 moveq #$0, d7 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_019330;             /* 0x019324..0x01932A btst.b #$0, $c(a2) ; beq.b $19330 */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x01932C neg.l $34(a2) */
L_019330:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_0193F0;                      /* 0x019330..0x019334 tst.w $5e(a2) ; bne.w $193f0 */
    if (rd16(m, a2 + 0x54u) != 0u) goto L_0193E4;                      /* 0x019338..0x01933C tst.w $54(a2) ; bne.w $193e4 */
    if (rd8(m, r->a[5] + 0x6175u) != 0u) goto L_0193F0;                /* 0x019340..0x019344 tst.b $6175(a5) ; bne.w $193f0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x0Cu);            /* 0x019348 move.b $c(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x01u); /* 0x01934C andi.b #$1, d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)r->d[0];              /* 0x019350 move.b d0, d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] << 1); /* 0x019352 lsl.b #$1, d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] | (uint8_t)r->d[1]); /* 0x019354 or.b d1, d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a2 + 0x01u);            /* 0x019356 move.b $1(a2), d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] & 0x03u); /* 0x01935A andi.b #$3, d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] ^ (uint8_t)r->d[1]); /* 0x01935E eor.b d1, d0 */
    if ((uint8_t)r->d[0] == 0x02u) goto L_0193F0;                      /* 0x019360..0x019364 cmpi.b #$2, d0 ; beq.w $193f0 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x62u));                  /* 0x019368 move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0007u)); /* 0x01936C andi.w #$7, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_01939E;                        /* 0x019370 bne.b $1939e */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x04u));                  /* 0x019372 move.w $4(a2), d0 */
    push_long(m, r, r->d[0]);                                          /* 0x019376 move.l d0, -(a7) */
    push_word(m, r, 0x0026u);                                          /* 0x019378 move.w #$26, -(a7) */
    push_long(m, r, 0x019380u);                                        /* 0x01937C jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x019380 addq.l #$6, a7 */
    r->d[0] = set_word(r->d[0], 0x009Cu);                              /* 0x019382 move.w #$9c, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[7])); /* 0x019386 add.w d7, d0 */
    push_long(m, r, r->d[0]);                                          /* 0x019388 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0]);                    /* 0x01938C move.w d0, d0 */
    push_long(m, r, 0x019394u);                                        /* 0x01938E jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x019394 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + 0x0001u)); /* 0x019398 addq.w #$1, d7 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] & 0x0001u)); /* 0x01939A andi.w #$1, d7 */
L_01939E:
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_0193D4;                  /* 0x01939E..0x0193A2 tst.b $6(a4) ; beq.b $193d4 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x0001u)); /* 0x0193A4 addq.w #$1, d6 */
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x0193A6 movea.l $aa(a2), a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)0x000Au;                    /* 0x0193AA adda.w #$a, a0 */
    if ((r->d[6] & 0x01u) == 0u) goto L_0193D4;                        /* 0x0193AE..0x0193B2 btst.b #$0, d6 ; beq.b $193d4 */
    r->d[0] = set_word(r->d[0], 0x0118u);                              /* 0x0193B4 move.w #$118, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x16u))); /* 0x0193B8 add.w $16(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x0193BC move.w d0, (a0)+ */
    wr16(m, r->a[0], 0x0000u); r->a[0] += 2u;                          /* 0x0193BE move.w #$0, (a0)+ */
    wr16(m, r->a[0], 0x0000u); r->a[0] += 2u;                          /* 0x0193C2 move.w #$0, (a0)+ */
    wr16(m, r->a[0], 0x000Bu); r->a[0] += 2u;                          /* 0x0193C6 move.w #$b, (a0)+ */
    r->d[0] = set_word(r->d[0], 0x003Au);                              /* 0x0193CA move.w #$3a, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | rd16(m, a2 + 0x0Cu))); /* 0x0193CE or.w $c(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x0193D2 move.w d0, (a0) */
L_0193D4:
    push_long(m, r, r->d[6]);                                          /* 0x0193D4 movem.l d5-d6, -(a7) */
    push_long(m, r, r->d[5]);
    push_long(m, r, 0x0193DCu);                                        /* 0x0193D8 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_0193DC:
    r->d[5] = rd32(m, r->a[7]);                                        /* 0x0193DC movem.l (a7)+, d5-d6 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    goto L_019330;                                                     /* 0x0193E0 bra.w $19330 */
L_0193E4:
    r->d[0] = 0x0u;                                                    /* 0x0193E4 moveq #$0, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a2 + 0x04u));                  /* 0x0193E6 move.w $4(a2), d1 */
    push_long(m, r, 0x0193F0u);                                        /* 0x0193EA jsr $4d7d6.l */
    if (spark(m, r) < 0) return -1;
L_0193F0:
    wr16(m, a2 + 0x5Au, 0x0052u);                                      /* 0x0193F0 move.w #$52, $5a(a2) */
    push_long(m, r, 0x0193FAu);                                        /* 0x0193F6 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x0193FA clr.w $5e(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x0193FE clr.w $54(a2) */
    wr32(m, a2 + 0x34u, 0x10000u);                                     /* 0x019402 move.l #$10000, $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01940A clr.l $38(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01940E clr.w $62(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x019412 move.w $20(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                      /* 0x019418 move.w #$30, $a8(a2) */
    r->a[3] = 0x0194C4u;                                               /* 0x01941E lea.l $194c4(pc), a3 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_01942E;             /* 0x019422..0x019428 btst.b #$0, $c(a2) ; beq.b $1942e */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x01942A neg.l $34(a2) */
L_01942E:
    if (rd16(m, a2 + 0x40u) != 0u) goto L_019464;                      /* 0x01942E..0x019432 tst.w $40(a2) ; bne.b $19464 */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_01947A;                  /* 0x019434..0x019438 tst.b $6(a4) ; beq.b $1947a */
    if (play_sound(m, r, 0x99u, 0x019448u) < 0) return -1;             /* 0x01943A..0x019448 jsr $7c16.l, sound 0x99 */
    wr32(m, a2 + 0x3Cu, 0xA0000u);                                     /* 0x01944C move.l #$a0000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFA000u);                                  /* 0x019454 move.l #$ffffa000, $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0002u);                                      /* 0x01945C..0x019462 move.w #$2, $5c(a2) ; bra.b $1947a */
    goto L_01947A;
L_019464:
    if (rd32(m, a2 + 0x34u) == 0u) goto L_019474;                      /* 0x019464..0x019468 tst.l $34(a2) ; beq.b $19474 */
    if ((int32_t)rd32(m, a2 + 0x3Cu) >= 0) goto L_019474;              /* 0x01946A..0x01946E tst.l $3c(a2) ; bpl.b $19474 */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x019470 clr.l $34(a2) */
L_019474:
    if ((int32_t)rd32(m, a2 + 0x08u) <= 0) goto L_0194B8;              /* 0x019474..0x019478 tst.l $8(a2) ; ble.b $194b8 */
L_01947A:
    if (rd32(m, r->a[4] + 0x0Cu) == 0u) goto L_0194A8;                 /* 0x01947A..0x01947E tst.l $c(a4) ; beq.b $194a8 */
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x019480 movea.l $aa(a2), a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)0x000Au;                    /* 0x019484 adda.w #$a, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3])); r->a[3] += 2u;      /* 0x019488 move.w (a3)+, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_0194A8;                        /* 0x01948A beq.b $194a8 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x16u))); /* 0x01948C add.w $16(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x019490 move.w d0, (a0)+ */
    wr16(m, r->a[0], 0x0000u); r->a[0] += 2u;                          /* 0x019492 move.w #$0, (a0)+ */
    wr16(m, r->a[0], 0x0000u); r->a[0] += 2u;                          /* 0x019496 move.w #$0, (a0)+ */
    wr16(m, r->a[0], 0x000Bu); r->a[0] += 2u;                          /* 0x01949A move.w #$b, (a0)+ */
    r->d[0] = set_word(r->d[0], 0x003Au);                              /* 0x01949E move.w #$3a, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | rd16(m, a2 + 0x0Cu))); /* 0x0194A2 or.w $c(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x0194A6 move.w d0, (a0) */
L_0194A8:
    push_long(m, r, r->a[3]);                                          /* 0x0194A8 movem.l a3, -(a7) */
    push_long(m, r, 0x0194B0u);                                        /* 0x0194AC jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_0194B0:
    r->a[3] = rd32(m, r->a[7]);                                        /* 0x0194B0 movem.l (a7)+, a3 */
    r->a[7] += 4u;
    goto L_01942E;                                                     /* 0x0194B4 bra.w $1942e */
L_0194B8:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x0194B8 clr.w $5c(a2) */
    wr16(m, a2 + 0xA8u, 0u);                                           /* 0x0194BC..0x0194C0 clr.w $a8(a2) ; jmp $5a74.w */
    r->pc = 0x005A74u; return 0;
}
