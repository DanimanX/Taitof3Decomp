/* ROM 0x0283BC: slide-in character name task with trailing ghosts (locals on A6: -0x14 index, -0x20 current x, -0x1C target x) */
#include "kk_auto.h"

int Kk_0283BC(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x000283BCu: goto L_0283BC;
    case 0x000283EAu: goto L_0283EA;
    case 0x00028416u: goto L_028416;
    case 0x0002842Au: goto L_02842A;
    case 0x00028484u: goto L_028484;
    case 0x00028508u: goto L_028508;
    case 0x000285B8u: goto L_0285B8;
    case 0x00028602u: goto L_028602;
    default: return -1;
    }

L_0283BC:
    r->d[0] = 0u;                                                      /* 0x0283BC moveq #$0, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[7]);               /* 0x0283BE move.b (a7), d0 */
    push_long(m, r, r->a[6]);                                          /* 0x0283C0 link.w a6, #$ffd0 */
    r->a[6] = r->a[7];
    r->a[7] -= 0x30u;
    wr16(m, r->a[6] - 0x14u, (uint16_t)r->d[0]);                       /* 0x0283C4 move.w d0, -$14(a6) */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                    /* 0x0283C8 move.w d0, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1])); /* 0x0283CA add.w d1, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x0283CC add.w d1, d0 */
    /* DATA 0x028326-0x028333: Name positioning records, three words per stack index, read at $283FA, $2840E and $28412. */
    r->a[0] = 0x00028326u + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u;  /* 0x0283CE lea.l $ff56(a16, d0.w * 2), a0 */
    wr16(m, r->a[6] - 0x30u, 0x0111u);                                 /* 0x0283D4 move.w #$111, -$30(a6) */
    wr16(m, r->a[6] - 0x2Eu, 0x00BEu);                                 /* 0x0283DA move.w #$be, -$2e(a6) */
    if (rd16(m, 0x001FFFFEu) != 0x0002u) goto L_0283FA;                /* 0x0283E0..0x0283E8 cmpi.w #$2, $1ffffe.l ; bne.b $283fa */
L_0283EA:
    r->a[0] = 0x0002836Eu + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u;  /* 0x0283EA lea.l $2836e(pc, d0.w), a0 */
    wr16(m, r->a[6] - 0x30u, 0x0118u);                                 /* 0x0283EE move.w #$118, -$30(a6) */
    wr16(m, r->a[6] - 0x2Eu, 0x0096u);                                 /* 0x0283F4 move.w #$96, -$2e(a6) */
L_0283FA:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x0283FA move.w (a0)+, d0 */
    r->a[0] += 2u;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0010u)); /* 0x0283FC addi.w #$10, d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x028400 swap d0 */
    r->d[0] = set_word(r->d[0], 0x8000u);                              /* 0x028402 move.w #$8000, d0 */
    wr32(m, r->a[6] - 0x1Cu, r->d[0]);                                 /* 0x028406 move.l d0, -$1c(a6) */
    wr32(m, r->a[6] - 0x20u, 0u);                                      /* 0x02840A clr.l -$20(a6) */
    wr16(m, r->a[6] - 0x18u, rd16(m, r->a[0]));                        /* 0x02840E move.w (a0)+, -$18(a6) */
    r->a[0] += 2u;
    wr16(m, r->a[6] - 0x16u, rd16(m, r->a[0]));                        /* 0x028412 move.w (a0)+, -$16(a6) */
    r->a[0] += 2u;
L_028416:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x14u));             /* 0x028416 move.w -$14(a6), d0 */
    if ((uint16_t)r->d[0] == 0x0005u) goto L_028488;                   /* 0x02841A..0x02841E cmpi.w #$5, d0 ; beq.b $28488 */
    if (rd16(m, 0x001FFFFEu) != 0x0002u) goto L_02842C;                /* 0x028420..0x028428 cmpi.w #$2, $1ffffe.l ; bne.b $2842c */
L_02842A:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x02842A subq.w #$1, d0 */
L_02842C:
    if ((uint16_t)r->d[0] == 0x000Bu) goto L_028488;                   /* 0x02842C..0x028430 cmpi.w #$b, d0 ; beq.b $28488 */
L_028432:
    r->d[0] = rd32(m, r->a[6] - 0x1Cu);                                /* 0x028432 move.l -$1c(a6), d0 */
    r->d[1] = rd32(m, r->a[6] - 0x20u);                                /* 0x028436 move.l -$20(a6), d1 */
    r->d[0] -= r->d[1];                                                /* 0x02843A sub.l d1, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 3);                       /* 0x02843C asr.l #$3, d0 */
    if ((int32_t)r->d[0] >= 32768) goto L_02844C;                      /* 0x02843E..0x028444 cmpi.l #$8000, d0 ; bge.b $2844c */
    r->d[0] = 0x00008000u;                                             /* 0x028446 move.l #$8000, d0 */
L_02844C:
    r->d[1] += r->d[0];                                                /* 0x02844C add.l d0, d1 */
    if ((int32_t)r->d[1] <= (int32_t)rd32(m, r->a[6] - 0x1Cu)) goto L_028458; /* 0x02844E..0x028452 cmp.l -$1c(a6), d1 ; ble.b $28458 */
    r->d[1] = rd32(m, r->a[6] - 0x1Cu);                                /* 0x028454 move.l -$1c(a6), d1 */
L_028458:
    wr32(m, r->a[6] - 0x20u, r->d[1]);                                 /* 0x028458 move.l d1, -$20(a6) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x18u));             /* 0x02845C move.w -$18(a6), d0 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[6] - 0x30u));             /* 0x028460 move.w -$30(a6), d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - rd16(m, r->a[6] - 0x20u))); /* 0x028464 sub.w -$20(a6), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[6] - 0x2Eu));             /* 0x028468 move.w -$2e(a6), d3 */
    r->d[4] = 0u;                                                      /* 0x02846C moveq #$0, d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[6] - 0x16u));             /* 0x02846E move.w -$16(a6), d4 */
    r->d[5] = set_word(r->d[5], 0x0322u);                              /* 0x028472 move.w #$322, d5 */
    push_long(m, r, 0x0002847Cu);                                      /* 0x028476 jsr $3e3c.l */
    if (Kk_003E3C(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x02847C move.w #$1, -(a7) */
    push_long(m, r, 0x00028484u);                                      /* 0x028480 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_028484:
    r->a[7] += 2u;                                                     /* 0x028484 addq.l #$2, a7 */
    goto L_028432;                                                     /* 0x028486 bra.b $28432 */
L_028488:
    wr16(m, r->a[6] - 0x2u, 0x0008u);                                  /* 0x028488 move.w #$8, -$2(a6) */
    wr32(m, r->a[6] - 0x10u, 0u);                                      /* 0x02848E clr.l -$10(a6) */
    wr32(m, r->a[6] - 0xCu, 0u);                                       /* 0x028492 clr.l -$c(a6) */
L_028496:
    r->d[0] = rd32(m, r->a[6] - 0x1Cu);                                /* 0x028496 move.l -$1c(a6), d0 */
    r->d[1] = rd32(m, r->a[6] - 0x20u);                                /* 0x02849A move.l -$20(a6), d1 */
    r->d[0] -= r->d[1];                                                /* 0x02849E sub.l d1, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 3);                       /* 0x0284A0 asr.l #$3, d0 */
    if ((int32_t)r->d[0] >= 32768) goto L_0284B0;                      /* 0x0284A2..0x0284A8 cmpi.l #$8000, d0 ; bge.b $284b0 */
    r->d[0] = 0x00008000u;                                             /* 0x0284AA move.l #$8000, d0 */
L_0284B0:
    r->d[1] += r->d[0];                                                /* 0x0284B0 add.l d0, d1 */
    if ((int32_t)r->d[1] <= (int32_t)rd32(m, r->a[6] - 0x1Cu)) goto L_0284BC; /* 0x0284B2..0x0284B6 cmp.l -$1c(a6), d1 ; ble.b $284bc */
    r->d[1] = rd32(m, r->a[6] - 0x1Cu);                                /* 0x0284B8 move.l -$1c(a6), d1 */
L_0284BC:
    wr32(m, r->a[6] - 0x20u, r->d[1]);                                 /* 0x0284BC move.l d1, -$20(a6) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x18u));             /* 0x0284C0 move.w -$18(a6), d0 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[6] - 0x30u));             /* 0x0284C4 move.w -$30(a6), d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - rd16(m, r->a[6] - 0x20u))); /* 0x0284C8 sub.w -$20(a6), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[6] - 0x2Eu));             /* 0x0284CC move.w -$2e(a6), d3 */
    r->d[4] = 0u;                                                      /* 0x0284D0 moveq #$0, d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[6] - 0x16u));             /* 0x0284D2 move.w -$16(a6), d4 */
    r->d[5] = set_word(r->d[5], 0x0322u);                              /* 0x0284D6 move.w #$322, d5 */
    if (rd16(m, r->a[6] - 0x14u) != 0x0005u) goto L_0284E6;            /* 0x0284DA..0x0284E0 cmpi.w #$5, -$14(a6) ; bne.b $284e6 */
    r->d[5] = set_word(r->d[5], 0x0320u);                              /* 0x0284E2 move.w #$320, d5 */
L_0284E6:
    push_long(m, r, 0x000284ECu);                                      /* 0x0284E6 jsr $3e3c.l */
    if (Kk_003E3C(m, r) < 0) return -1;
    if (rd16(m, r->a[6] - 0x14u) == 0x0005u) goto L_028516;            /* 0x0284EC..0x0284F2 cmpi.w #$5, -$14(a6) ; beq.b $28516 */
    if (rd16(m, 0x001FFFFEu) == 0x0002u) goto L_028508;                /* 0x0284F4..0x0284FC cmpi.w #$2, $1ffffe.l ; beq.b $28508 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 0x0025u)); /* 0x0284FE subi.w #$25, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - 0x0020u)); /* 0x028502 subi.w #$20, d3 */
    goto L_02850A;                                                     /* 0x028506 bra.b $2850a */
L_028508:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 0x0007u)); /* 0x028508 subq.w #$7, d2 */
L_02850A:
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] + 0x0002u)); /* 0x02850A addq.w #$2, d4 */
    r->d[0] = set_word(r->d[0], 0x14C5u);                              /* 0x02850C move.w #$14c5, d0 */
    push_long(m, r, 0x00028516u);                                      /* 0x028510 jsr $3e3c.l */
    if (Kk_003E3C(m, r) < 0) return -1;
L_028516:
    wr16(m, r->a[6] - 0x2u, (uint16_t)(rd16(m, r->a[6] - 0x2u) - 0x0001u)); /* 0x028516..0x02851A subq.w #$1, -$2(a6) ; bpl.b $2856c */
    if ((int16_t)rd16(m, r->a[6] - 0x2u) >= 0) goto L_02856C;
    r->d[0] = rd32(m, r->a[6] - 0x20u);                                /* 0x02851C move.l -$20(a6), d0 */
    r->d[1] = rd32(m, r->a[6] - 0x10u);                                /* 0x028520 move.l -$10(a6), d1 */
    r->d[0] -= r->d[1];                                                /* 0x028524 sub.l d1, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 3);                       /* 0x028526 asr.l #$3, d0 */
    if ((int32_t)r->d[0] >= (int32_t)rd32(m, r->a[6] - 0xCu)) goto L_02853E; /* 0x028528..0x02852C cmp.l -$c(a6), d0 ; bge.b $2853e */
    if ((int32_t)r->d[0] >= 32768) goto L_02855C;                      /* 0x02852E..0x028534 cmpi.l #$8000, d0 ; bge.b $2855c */
    r->d[0] = 0x00008000u;                                             /* 0x028536 move.l #$8000, d0 */
    goto L_02855C;                                                     /* 0x02853C bra.b $2855c */
L_02853E:
    r->d[2] = 0x00004000u;                                             /* 0x02853E move.l #$4000, d2 */
    if (rd16(m, r->a[6] - 0x14u) == 0x0005u) goto L_028552;            /* 0x028544..0x02854A cmpi.w #$5, -$14(a6) ; beq.b $28552 */
    r->d[2] = 0x0000B000u;                                             /* 0x02854C move.l #$b000, d2 */
L_028552:
    r->d[0] = rd32(m, r->a[6] - 0xCu);                                 /* 0x028552 move.l -$c(a6), d0 */
    r->d[0] += r->d[2];                                                /* 0x028556 add.l d2, d0 */
    wr32(m, r->a[6] - 0xCu, r->d[0]);                                  /* 0x028558 move.l d0, -$c(a6) */
L_02855C:
    r->d[1] += r->d[0];                                                /* 0x02855C add.l d0, d1 */
    if ((int32_t)r->d[1] <= (int32_t)rd32(m, r->a[6] - 0x20u)) goto L_028568; /* 0x02855E..0x028562 cmp.l -$20(a6), d1 ; ble.b $28568 */
    r->d[1] = rd32(m, r->a[6] - 0x20u);                                /* 0x028564 move.l -$20(a6), d1 */
L_028568:
    wr32(m, r->a[6] - 0x10u, r->d[1]);                                 /* 0x028568 move.l d1, -$10(a6) */
L_02856C:
    if (rd16(m, r->a[6] - 0x14u) == 0x0005u) goto L_0285BE;            /* 0x02856C..0x028572 cmpi.w #$5, -$14(a6) ; beq.b $285be */
    r->d[7] = 0xEu;                                                    /* 0x028574 moveq #$e, d7 */
    r->d[6] = rd32(m, r->a[6] - 0x20u);                                /* 0x028576 move.l -$20(a6), d6 */
    r->d[6] -= rd32(m, r->a[6] - 0x10u);                               /* 0x02857A sub.l -$10(a6), d6 */
    r->d[6] = (uint32_t)((int32_t)r->d[6] >> 4);                       /* 0x02857E asr.l #$4, d6 */
    r->a[3] = r->d[6];                                                 /* 0x028580 movea.l d6, a3 */
    r->d[6] = rd32(m, r->a[6] - 0x30u);                                /* 0x028582 move.l -$30(a6), d6 */
    r->d[6] = set_word(r->d[6], 0x8000u);                              /* 0x028586 move.w #$8000, d6 */
    r->d[6] -= rd32(m, r->a[6] - 0x20u);                               /* 0x02858A sub.l -$20(a6), d6 */
L_02858E:
    r->d[6] += r->a[3];                                                /* 0x02858E add.l a3, d6 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x18u));             /* 0x028590 move.w -$18(a6), d0 */
    r->d[2] = r->d[6];                                                 /* 0x028594 move.l d6, d2 */
    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);                       /* 0x028596 swap d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[6] - 0x2Eu));             /* 0x028598 move.w -$2e(a6), d3 */
    r->d[4] = 0u;                                                      /* 0x02859C moveq #$0, d4 */
    r->d[4] = set_word(r->d[4], 0xFFFFu);                              /* 0x02859E move.w #$ffff, d4 */
    r->d[5] = set_word(r->d[5], 0x0322u);                              /* 0x0285A2 move.w #$322, d5 */
    push_long(m, r, 0x000285ACu);                                      /* 0x0285A6 jsr $3e3c.l */
    if (Kk_003E3C(m, r) < 0) return -1;
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x0285AC dbra d7, $2858e */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_02858E;
    push_word(m, r, 0x0001u);                                          /* 0x0285B0 move.w #$1, -(a7) */
    push_long(m, r, 0x000285B8u);                                      /* 0x0285B4 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0285B8:
    r->a[7] += 2u;                                                     /* 0x0285B8 addq.l #$2, a7 */
    goto L_028496;                                                     /* 0x0285BA bra.w $28496 */
L_0285BE:
    r->d[7] = 6u;                                                      /* 0x0285BE moveq #$6, d7 */
    r->d[6] = rd32(m, r->a[6] - 0x20u);                                /* 0x0285C0 move.l -$20(a6), d6 */
    r->d[6] -= rd32(m, r->a[6] - 0x10u);                               /* 0x0285C4 sub.l -$10(a6), d6 */
    r->d[6] = (uint32_t)((int32_t)r->d[6] >> 3);                       /* 0x0285C8 asr.l #$3, d6 */
    r->a[3] = r->d[6];                                                 /* 0x0285CA movea.l d6, a3 */
    r->d[6] = rd32(m, r->a[6] - 0x30u);                                /* 0x0285CC move.l -$30(a6), d6 */
    r->d[6] = set_word(r->d[6], 0x8000u);                              /* 0x0285D0 move.w #$8000, d6 */
    r->d[6] -= rd32(m, r->a[6] - 0x20u);                               /* 0x0285D4 sub.l -$20(a6), d6 */
L_0285D8:
    r->d[6] += r->a[3];                                                /* 0x0285D8 add.l a3, d6 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x18u));             /* 0x0285DA move.w -$18(a6), d0 */
    r->d[2] = r->d[6];                                                 /* 0x0285DE move.l d6, d2 */
    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);                       /* 0x0285E0 swap d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[6] - 0x2Eu));             /* 0x0285E2 move.w -$2e(a6), d3 */
    r->d[4] = 0u;                                                      /* 0x0285E6 moveq #$0, d4 */
    r->d[4] = set_word(r->d[4], 0xFFFEu);                              /* 0x0285E8 move.w #$fffe, d4 */
    r->d[5] = set_word(r->d[5], 0x0320u);                              /* 0x0285EC move.w #$320, d5 */
    push_long(m, r, 0x000285F6u);                                      /* 0x0285F0 jsr $3e3c.l */
    if (Kk_003E3C(m, r) < 0) return -1;
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x0285F6 dbra d7, $285d8 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_0285D8;
    push_word(m, r, 0x0001u);                                          /* 0x0285FA move.w #$1, -(a7) */
    push_long(m, r, 0x00028602u);                                      /* 0x0285FE jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_028602:
    r->a[7] += 2u;                                                     /* 0x028602 addq.l #$2, a7 */
    goto L_028496;                                                     /* 0x028604 bra.w $28496 */
}
