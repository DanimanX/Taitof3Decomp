/* ROM 0x04E3EE: scenery strip objects: draw the tile columns A2+0xA..0xC that are in the visible range (A2+0xE). 0x04E3AA: no animation; 0x04E3BA / 0x04E3DE: init; 0x04E3EE: with the frame timer 0x04DAF6; 0x04E410 (init) / 0x04E428: the same with the random timer 0x04DB2C (nothing in the ROM refers to 0x04E410) */
#include "kk_auto.h"

/* ROM 0x04DAD0: start the frame list at A0: cursor A2+4, no pause; A2+2 = the script after its end mark */
static int sKk_04DAD0(const f3mem_t *m, f3regs_t *r)
{

    r->a[1] = r->a[2] + 0x4u;                                          /* 0x04DAD0 lea.l $4(a2), a1 */
    r->d[0] = r->a[0];                                                 /* 0x04DAD4 move.l a0, d0 */
    r->d[0] -= r->a[6];                                                /* 0x04DAD6 sub.l a6, d0 */
    wr16(m, r->a[1], (uint16_t)r->d[0]);                               /* 0x04DAD8 move.w d0, (a1) */
    wr8(m, r->a[1] + 0x4u, rd8(m, r->a[0] + 0x1u));                    /* 0x04DADA move.b $1(a0), $4(a1) */
    wr8(m, r->a[1] + 0x5u, 0u);                                        /* 0x04DAE0 clr.b $5(a1) */
    wr16(m, r->a[1] + 0x2u, 0u);                                       /* 0x04DAE4 clr.w $2(a1) */
L_04DAE8:
    r->a[0] += 2u;
    if ((int16_t)rd16(m, r->a[0] - 2u) >= 0) goto L_04DAE8;                 /* 0x04DAE8..0x04DAEA tst.w (a0)+ ; bpl.b $4dae8 */
    r->d[0] = r->a[0];                                                 /* 0x04DAEC move.l a0, d0 */
    r->d[0] -= r->a[6];                                                /* 0x04DAEE sub.l a6, d0 */
    wr16(m, r->a[2] + 0x2u, (uint16_t)r->d[0]);                        /* 0x04DAF0 move.w d0, $2(a2) */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04DAF4 rts  */
    return 0;
}

/* ROM 0x04DAF6: frame timer of a scenery animation (A2+4 cursor, +6 pause, +8 frame time); returns 0 for a new frame (Z = 1), else 1 */
static int sKk_04DAF6(const f3mem_t *m, f3regs_t *r)
{

    r->a[1] = r->a[2] + 0x4u;                                          /* 0x04DAF6 lea.l $4(a2), a1 */
    if (rd16(m, r->a[1] + 0x2u) != 0u) goto L_04DB24;                  /* 0x04DAFA..0x04DAFE tst.w $2(a1) ; bne.b $4db24 */
    wr8(m, r->a[1] + 0x4u, (uint8_t)(rd8(m, r->a[1] + 0x4u) - 0x01u)); /* 0x04DB00..0x04DB04 subq.b #$1, $4(a1) ; bne.b $4db22 */
    if (rd8(m, r->a[1] + 0x4u) != 0u) { r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 1; }
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1]));                     /* 0x04DB06 move.w (a1), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[6] + 0x00000002u + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x04DB08..0x04DB0C move.w $2(a6, d0.w), d1 ; bpl.b $4db16 */
    if ((int16_t)r->d[1] >= 0) goto L_04DB16;
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1])); /* 0x04DB0E add.w d1, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x04DB10 add.w d1, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[6] + 0x00000002u + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x04DB12 move.w $2(a6, d0.w), d1 */
L_04DB16:
    r->d[1] = set_word(r->d[1], (uint16_t)(int16_t)(int8_t)r->d[1]);   /* 0x04DB16 ext.w d1 */
    wr8(m, r->a[1] + 0x4u, (uint8_t)r->d[1]);                          /* 0x04DB18 move.b d1, $4(a1) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0002u)); /* 0x04DB1C addq.w #$2, d0 */
    wr16(m, r->a[1], (uint16_t)r->d[0]);                               /* 0x04DB1E move.w d0, (a1) */
    r->d[0] = 0u;                                                      /* 0x04DB20 moveq #$0, d0 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04DB22 rts  */
    return 0;
L_04DB24:
    wr16(m, r->a[1] + 0x2u, (uint16_t)(rd16(m, r->a[1] + 0x2u) - 0x0001u)); /* 0x04DB24 subq.w #$1, $2(a1) */
    r->d[0] = 0xFFFFFFFFu;                                             /* 0x04DB28 moveq #$ff, d0 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04DB2A rts  */
    return 1;
}

/* ROM 0x04DAC6: start the frame list at A0 with a random pause */
static int sKk_04DAC6(const f3mem_t *m, f3regs_t *r)
{

    push_long(m, r, 0x0004DACAu);                                      /* 0x04DAC6 jsr $4dad0(pc) */
    if (sKk_04DAD0(m, r) < 0) return -1;
    push_long(m, r, 0x0004DACEu);                                      /* 0x04DACA jsr $4db6c(pc) */
    if (Kk_04DB6C(m, r) < 0) return -1;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04DACE rts  */
    return 0;
}

/* ROM 0x04DB2C: the frame timer with a random pause and number of loops (+9); returns 0 for a new frame (Z = 1), else 1 (Kk_04DB2C does not report Z) */
static int sKk_04DB2C(const f3mem_t *m, f3regs_t *r)
{

    r->a[1] = r->a[2] + 0x4u;                                          /* 0x04DB2C lea.l $4(a2), a1 */
    if (rd16(m, r->a[1] + 0x2u) != 0u) goto L_04DB64;                  /* 0x04DB30..0x04DB34 tst.w $2(a1) ; bne.b $4db64 */
    wr8(m, r->a[1] + 0x4u, (uint8_t)(rd8(m, r->a[1] + 0x4u) - 0x01u)); /* 0x04DB36..0x04DB3A subq.b #$1, $4(a1) ; bne.b $4db62 */
    if (rd8(m, r->a[1] + 0x4u) != 0u) { r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 1; }
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1]));                     /* 0x04DB3C move.w (a1), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[6] + 0x00000002u + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x04DB3E..0x04DB42 move.w $2(a6, d0.w), d1 ; bpl.b $4db56 */
    if ((int16_t)r->d[1] >= 0) goto L_04DB56;
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1])); /* 0x04DB44 add.w d1, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x04DB46 add.w d1, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[6] + 0x00000002u + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x04DB48 move.w $2(a6, d0.w), d1 */
    wr8(m, r->a[1] + 0x5u, (uint8_t)(rd8(m, r->a[1] + 0x5u) - 0x01u)); /* 0x04DB4C..0x04DB50 subq.b #$1, $5(a1) ; bpl.b $4db56 */
    if ((int8_t)rd8(m, r->a[1] + 0x5u) >= 0) goto L_04DB56;
    push_long(m, r, 0x0004DB56u);                                      /* 0x04DB52 jsr $4db6c(pc) */
    if (Kk_04DB6C(m, r) < 0) return -1;
L_04DB56:
    r->d[1] = set_word(r->d[1], (uint16_t)(int16_t)(int8_t)r->d[1]);   /* 0x04DB56 ext.w d1 */
    wr8(m, r->a[1] + 0x4u, (uint8_t)r->d[1]);                          /* 0x04DB58 move.b d1, $4(a1) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0002u)); /* 0x04DB5C addq.w #$2, d0 */
    wr16(m, r->a[1], (uint16_t)r->d[0]);                               /* 0x04DB5E move.w d0, (a1) */
    r->d[0] = 0u;                                                      /* 0x04DB60 moveq #$0, d0 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04DB62 rts  */
    return 0;
L_04DB64:
    wr16(m, r->a[1] + 0x2u, (uint16_t)(rd16(m, r->a[1] + 0x2u) - 0x0001u)); /* 0x04DB64 subq.w #$1, $2(a1) */
    r->d[0] = 0xFFFFFFFFu;                                             /* 0x04DB68 moveq #$ff, d0 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04DB6A rts  */
    return 1;
}

int Kk_04E3EE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0004E39Au: goto L_04E39A;
    case 0x0004E3AAu: goto L_04E3AA;
    case 0x0004E3BAu: goto L_04E3BA;
    case 0x0004E3DEu: goto L_04E3DE;
    case 0x0004E3EEu: goto L_04E3EE;
    case 0x0004E410u: goto L_04E410;
    case 0x0004E428u: goto L_04E428;
    default: goto L_04E3EE;
    }

L_04E2BC:
    r->d[0] = set_word(r->d[0], rd16(m, rd32(m, r->a[2] + 0xEu) + 0x8u)); /* 0x04E2BC move.w ([$e, a2], $8), d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                    /* 0x04E2C4 move.w d0, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x013Fu)); /* 0x04E2C6 addi.w #$13f, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)r->d[0] >> 5));    /* 0x04E2CA asr.w #$5, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)r->d[1] >> 5));    /* 0x04E2CC asr.w #$5, d1 */
    goto L_04E2DC;                                                     /* 0x04E2CE bra.b $4e2dc */
L_04E2D0:
    r->a[0] = rd32(m, r->a[2] + 0xEu);                                 /* 0x04E2D0 movea.l $e(a2), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 0x0u));              /* 0x04E2D4 move.w $0(a0), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x2u));              /* 0x04E2D8 move.w $2(a0), d1 */
L_04E2DC:
    r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 0xAu));              /* 0x04E2DC move.w $a(a2), d2 */
    if ((int16_t)r->d[2] > (int16_t)r->d[1]) goto L_04E330;            /* 0x04E2E0..0x04E2E2 cmp.w d1, d2 ; bgt.w $4e330 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[2] + 0xCu));              /* 0x04E2E6 move.w $c(a2), d3 */
    if ((int16_t)r->d[3] < (int16_t)r->d[0]) goto L_04E330;            /* 0x04E2EA..0x04E2EC cmp.w d0, d3 ; blt.w $4e330 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[2] + 0x4u));              /* 0x04E2F0 move.w $4(a2), d5 */
    r->d[4] = 0u;                                                      /* 0x04E2F4 moveq #$0, d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, r->a[6] + (uint32_t)(int32_t)(int16_t)r->d[5]); /* 0x04E2F6 move.b (a6, d5.w), d4 */
    r->d[4] = (uint32_t)((uint32_t)(uint16_t)rd16(m, r->a[6] + 0x4u) * (uint32_t)(uint16_t)r->d[4]); /* 0x04E2FA mulu.w $4(a6), d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] + (uint16_t)r->d[3])); /* 0x04E2FE add.w d3, d4 */
    if ((int16_t)r->d[3] <= (int16_t)r->d[1]) goto L_04E306;           /* 0x04E300..0x04E302 cmp.w d1, d3 ; ble.b $4e306 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[1]);                    /* 0x04E304 move.w d1, d3 */
L_04E306:
    if ((int16_t)r->d[2] >= (int16_t)r->d[0]) goto L_04E30C;           /* 0x04E306..0x04E308 cmp.w d0, d2 ; bge.b $4e30c */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]);                    /* 0x04E30A move.w d0, d2 */
L_04E30C:
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] - (uint16_t)r->d[3])); /* 0x04E30C sub.w d3, d4 */
    r->a[3] = r->a[6] + 0x00000008u + (uint32_t)(int32_t)(int16_t)r->d[4] * 4u; /* 0x04E30E lea.l $8(a6, d4.w), a3 */
    r->a[6] = rd32(m, r->a[2] + 0x12u);                                /* 0x04E312 movea.l $12(a2), a6 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[3]);                    /* 0x04E316 move.w d3, d5 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - (uint16_t)r->d[2])); /* 0x04E318 sub.w d2, d3 */
L_04E31A:
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] & 0x000Fu)); /* 0x04E31A andi.w #$f, d5 */
    r->a[0] = r->a[6] + 0x00000008u + (uint32_t)(int32_t)(int16_t)r->d[5] * 8u; /* 0x04E31E lea.l $8(a6, d5.w), a0 */
    r->a[1] = rd32(m, r->a[3]);                                        /* 0x04E322 movea.l (a3)+, a1 */
    r->a[3] += 4u;
    push_long(m, r, 0x0004E32Au);                                      /* 0x04E324 jsr $407a.l */
    if (Kk_00407A(m, r) < 0) return -1;
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] - 0x0001u)); /* 0x04E32A subq.w #$1, d5 */
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));             /* 0x04E32C dbra d3, $4e31a */
    if ((uint16_t)r->d[3] != 0xFFFFu) goto L_04E31A;
L_04E330:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04E330 rts  */
    return 0;
L_04E39A:    /* step of the script: jmp ([a4]) */
    wr32(m, r->a[2] - 0xCu, 0x0004E3AAu);                              /* 0x04E39A move.l #$4e3aa, -$c(a2) */
    push_long(m, r, 0x0004E3A6u);                                      /* 0x04E3A2 jsr $4dab2(pc) */
    if (Kk_04DAB2(m, r) < 0) return -1;
    goto L_04E2BC;                                                     /* 0x04E3A6 bra.w $4e2bc */
L_04E3AA:
    r->a[6] = rd32(m, r->a[2] - 0x8u);                                 /* 0x04E3AA movea.l -$8(a2), a6 */
    r->a[4] = r->a[6];                                                 /* 0x04E3AE movea.l a6, a4 */
    r->a[4] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[2]);           /* 0x04E3B0 adda.w (a2), a4 */
    push_long(m, r, 0x0004E3B6u);                                      /* 0x04E3B2 jsr $4dc7c(pc) */
    r->pc = 0x0004DC7Cu;
    { const int k = Kk_04DC7C(m, r); if (k != 0) return k < 0 ? -1 : 0; } /* 1: the script went to a new handler, which has returned to our caller */
    goto L_04E2D0;                                                     /* 0x04E3B6 bra.w $4e2d0 */
L_04E3BA:
    wr32(m, r->a[2] - 0xCu, 0x0004E3EEu);                              /* 0x04E3BA move.l #$4e3ee, -$c(a2) */
    push_long(m, r, 0x0004E3C6u);                                      /* 0x04E3C2 jsr $4dad0(pc) */
    if (sKk_04DAD0(m, r) < 0) return -1;
    wr8(m, a5 + 0x5E98u, (uint8_t)~rd8(m, a5 + 0x5E98u));              /* 0x04E3C6..0x04E3CA not.b $5e98(a5) ; bmi.b $4e3d6 */
    if ((int8_t)rd8(m, a5 + 0x5E98u) < 0) goto L_04E3D6;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2] + 0x8u);        /* 0x04E3CC move.b $8(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((int8_t)r->d[0] >> 1); /* 0x04E3D0 asr.b #$1, d0 */
    wr8(m, r->a[2] + 0x8u, (uint8_t)r->d[0]);                          /* 0x04E3D2 move.b d0, $8(a2) */
L_04E3D6:
    push_long(m, r, 0x0004E3DAu);                                      /* 0x04E3D6 jsr $4daf6(pc) */
    if (sKk_04DAF6(m, r) < 0) return -1;
    goto L_04E2BC;                                                     /* 0x04E3DA bra.w $4e2bc */
L_04E3DE:
    wr32(m, r->a[2] - 0xCu, 0x0004E3EEu);                              /* 0x04E3DE move.l #$4e3ee, -$c(a2) */
    push_long(m, r, 0x0004E3EAu);                                      /* 0x04E3E6 jsr $4dad0(pc) */
    if (sKk_04DAD0(m, r) < 0) return -1;
    goto L_04E2BC;                                                     /* 0x04E3EA bra.w $4e2bc */
L_04E3EE:
    r->a[6] = rd32(m, r->a[2] - 0x8u);                                 /* 0x04E3EE movea.l -$8(a2), a6 */
    r->a[4] = r->a[6];                                                 /* 0x04E3F2 movea.l a6, a4 */
    r->a[4] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[2]);           /* 0x04E3F4 adda.w (a2), a4 */
    push_long(m, r, 0x0004E3FAu);                                      /* 0x04E3F6 jsr $4dc7c(pc) */
    r->pc = 0x0004DC7Cu;
    { const int k = Kk_04DC7C(m, r); if (k != 0) return k < 0 ? -1 : 0; } /* 1: the script went to a new handler, which has returned to our caller */
    if ((rd8(m, a5 + 0x13A9u) & 0x1u) != 0u) goto L_04E2D0;            /* 0x04E3FA..0x04E400 btst.b #$0, $13a9(a5) ; bne.w $4e2d0 */
    push_long(m, r, 0x0004E408u);                                      /* 0x04E404 jsr $4daf6(pc) */
    { const int k = sKk_04DAF6(m, r); if (k < 0) return -1; if (k != 0) goto L_04E2D0; }                                           /* 0x04E408 bne.w $4e2d0 */
    goto L_04E2BC;                                                     /* 0x04E40C bra.w $4e2bc */
L_04E410:
    wr32(m, r->a[2] - 0xCu, 0x0004E428u);                              /* 0x04E410 move.l #$4e428, -$c(a2) */
    r->a[0] += 0x6u;                                                   /* 0x04E418 lea.l $6(a0), a0 */
    push_long(m, r, 0x0004E420u);                                      /* 0x04E41C jsr $4dac6(pc) */
    if (sKk_04DAC6(m, r) < 0) return -1;
    push_long(m, r, 0x0004E424u);                                      /* 0x04E420 jsr $4db2c(pc) */
    if (sKk_04DB2C(m, r) < 0) return -1;
    goto L_04E2BC;                                                     /* 0x04E424 bra.w $4e2bc */
L_04E428:
    r->a[6] = rd32(m, r->a[2] - 0x8u);                                 /* 0x04E428 movea.l -$8(a2), a6 */
    r->a[4] = r->a[6];                                                 /* 0x04E42C movea.l a6, a4 */
    r->a[4] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[2]);           /* 0x04E42E adda.w (a2), a4 */
    push_long(m, r, 0x0004E434u);                                      /* 0x04E430 jsr $4dc7c(pc) */
    r->pc = 0x0004DC7Cu;
    { const int k = Kk_04DC7C(m, r); if (k != 0) return k < 0 ? -1 : 0; } /* 1: the script went to a new handler, which has returned to our caller */
    if ((rd8(m, a5 + 0x13A9u) & 0x1u) != 0u) goto L_04E2D0;            /* 0x04E434..0x04E43A btst.b #$0, $13a9(a5) ; bne.w $4e2d0 */
    push_long(m, r, 0x0004E442u);                                      /* 0x04E43E jsr $4db2c(pc) */
    { const int k = sKk_04DB2C(m, r); if (k < 0) return -1; if (k != 0) goto L_04E2D0; }                                           /* 0x04E442 bne.w $4e2d0 */
    goto L_04E2BC;                                                     /* 0x04E446 bra.w $4e2bc */
}
