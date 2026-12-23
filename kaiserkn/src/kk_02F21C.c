/* ROM 0x02F21C, 0x02F24E, 0x02F280, 0x02F318, 0x02F384, 0x02F3B8, 0x02F466: CPU fighter against a projectile (A3+0x2C, A3+0x30):
 * handlers of the table at 0x02F0A4 (chosen by 0x02F1E8); when no projectile flies any more they go to 0x02E88C. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02F21C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02F24Cu: goto L_02F24C;
    case 0x02F24Eu: goto L_02F24E;          /* entered by a branch from another fragment */
    case 0x02F27Eu: goto L_02F27E;
    case 0x02F280u: goto L_02F280;          /* entered by a branch from another fragment */
    case 0x02F2BAu: goto L_02F2BA;
    case 0x02F2BCu: goto L_02F2BC;          /* entered by a branch from another fragment */
    case 0x02F2C4u: goto L_02F2C4;
    case 0x02F2CAu: goto L_02F2CA;
    case 0x02F314u: goto L_02F314;
    case 0x02F318u: goto L_02F318;          /* entered by a branch from another fragment */
    case 0x02F354u: goto L_02F354;
    case 0x02F356u: goto L_02F356;          /* entered by a branch from another fragment */
    case 0x02F35Eu: goto L_02F35E;
    case 0x02F364u: goto L_02F364;
    case 0x02F380u: goto L_02F380;
    case 0x02F384u: goto L_02F384;          /* entered by a branch from another fragment */
    case 0x02F3B4u: goto L_02F3B4;
    case 0x02F3B8u: goto L_02F3B8;          /* entered by a branch from another fragment */
    case 0x02F3F8u: goto L_02F3F8;
    case 0x02F40Au: goto L_02F40A;
    case 0x02F41Cu: goto L_02F41C;
    case 0x02F442u: goto L_02F442;
    case 0x02F462u: goto L_02F462;
    case 0x02F466u: goto L_02F466;          /* entered by a branch from another fragment */
    case 0x02F4A2u: goto L_02F4A2;
    case 0x02F4B4u: goto L_02F4B4;
    case 0x02F4BAu: goto L_02F4BA;
    case 0x02F4DCu: goto L_02F4DC;
    default: break;
    }
L_02F21C:
    if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x2Cu) + 1u) < 0) goto L_02F232; /* 0x02F21C tst.w ([$2c, a3], $1) ; 0x02F224 bmi.b $2f232 */
    if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) { r->pc = 0x02E88Cu; return 0; } /* 0x02F226 tst.w ([$30, a3], $1) ; 0x02F22E bpl.w $2e88c */
L_02F232:
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[2] + 1u)));    /* 0x02F232 move.b $1(a2), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] & 3u));            /* 0x02F236 andi.b #$3, d0 */
    if ((uint8_t)r->d[0] == 0u) goto L_02F240;                       /* 0x02F23A beq.b $2f240 */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02F23C clr.w $58(a2) */
L_02F240:
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                  /* 0x02F240 move.b #$ff, $67(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02F24Cu);                           /* 0x02F246 jsr $2a8a2.l */
L_02F24C:
    goto L_02F21C;                                                   /* 0x02F24C bra.b $2f21c */
L_02F24E:
    if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x2Cu) + 1u) < 0) goto L_02F264; /* 0x02F24E tst.w ([$2c, a3], $1) ; 0x02F256 bmi.b $2f264 */
    if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) { r->pc = 0x02E88Cu; return 0; } /* 0x02F258 tst.w ([$30, a3], $1) ; 0x02F260 bpl.w $2e88c */
L_02F264:
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[2] + 1u)));    /* 0x02F264 move.b $1(a2), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] & 3u));            /* 0x02F268 andi.b #$3, d0 */
    if ((uint8_t)r->d[0] == 0u) goto L_02F272;                       /* 0x02F26C beq.b $2f272 */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02F26E clr.w $58(a2) */
L_02F272:
    CALL(Kk_02A770, 0x02A770u, 0x02F278u);                           /* 0x02F272 jsr $2a770.l */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02F27Eu);                           /* 0x02F278 jsr $2a8a2.l */
L_02F27E:
    goto L_02F24E;                                                   /* 0x02F27E bra.b $2f24e */
L_02F280:
    CALL(Kk_02ADD8, 0x02ADD8u, 0x02F286u);                           /* 0x02F280 jsr $2add8.l */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                  /* 0x02F286 move.w d0, d4 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[4]);                  /* 0x02F288 move.w d4, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 4u));           /* 0x02F28A subq.w #$4, d5 */
L_02F28C:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) < 0) goto L_02F2A2; /* 0x02F28C tst.b ([$2c, a3], $1) ; 0x02F294 bmi.b $2f2a2 */
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) { r->pc = 0x02E88Cu; return 0; } /* 0x02F296 tst.b ([$30, a3], $1) ; 0x02F29E bpl.w $2e88c */
L_02F2A2:
    CALL(Kk_02ACB4, 0x02ACB4u, 0x02F2A8u);                           /* 0x02F2A2 jsr $2acb4.l */
    if ((int16_t)r->d[0] <= (int16_t)r->d[5]) goto L_02F24E;         /* 0x02F2A8 cmp.w d5, d0 ; 0x02F2AA ble.b $2f24e */
    if ((int16_t)r->d[0] <= (int16_t)r->d[4]) goto L_02F2BC;         /* 0x02F2AC cmp.w d4, d0 ; 0x02F2AE ble.b $2f2bc */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02F2B0 clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02F2BAu);                           /* 0x02F2B4 jsr $2a8a2.l */
L_02F2BA:
    goto L_02F28C;                                                   /* 0x02F2BA bra.b $2f28c */
L_02F2BC:
    r->d[0] = 4u;                                                    /* 0x02F2BC moveq #$4, d0 */
    CALL(Kk_02AA22, 0x02AA22u, 0x02F2C4u);                           /* 0x02F2BE jsr $2aa22.l */
L_02F2C4:
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02F2CAu);                           /* 0x02F2C4 jsr $2a8a2.l */
L_02F2CA:
    if ((int32_t)r->d[7] >= 0) { r->pc = 0x02E88Cu; return 0; }      /* 0x02F2CA tst.l d7 ; 0x02F2CC bpl.w $2e88c */
    if (rd16(m, r->a[3] + 0x5Cu) == 9u) goto L_02F446;               /* 0x02F2D0 cmpi.w #$9, $5c(a3) ; 0x02F2D6 beq.w $2f446 */
    if ((int32_t)rd32(m, r->a[2] + 0x3Cu) >= 0) goto L_02F2C4;       /* 0x02F2DA tst.l $3c(a2) ; 0x02F2DE bpl.b $2f2c4 */
    if ((int16_t)rd16(m, r->a[2] + 8u) > 0x40) goto L_02F2C4;        /* 0x02F2E0 cmpi.w #$40, $8(a2) ; 0x02F2E6 bgt.b $2f2c4 */
    if (rd16(m, r->a[3] + 0x5Cu) == 4u) goto L_02F2F8;               /* 0x02F2E8 cmpi.w #$4, $5c(a3) ; 0x02F2EE beq.b $2f2f8 */
    if (rd16(m, r->a[3] + 0x5Cu) != 8u) goto L_02F2C4;               /* 0x02F2F0 cmpi.w #$8, $5c(a3) ; 0x02F2F6 bne.b $2f2c4 */
L_02F2F8:
    r->d[0] = set_word(r->d[0], 0x34u);                              /* 0x02F2F8 move.w #$34, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02F2FC swap d0 */
    r->d[0] = set_word(r->d[0], 0x22u);                              /* 0x02F2FE move.w #$22, d0 */
    r->d[1] = 0x900030u;                                             /* 0x02F302 move.l #$900030, d1 */
    r->d[4] = 0x900050u;                                             /* 0x02F308 move.l #$900050, d4 */
    CALL(Kk_02AAB8, 0x02AAB8u, 0x02F314u);                           /* 0x02F30E jsr $2aab8.l */
L_02F314:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02F314 bra.w $2e88c */
L_02F318:
    CALL(Kk_02ADD8, 0x02ADD8u, 0x02F31Eu);                           /* 0x02F318 jsr $2add8.l */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                  /* 0x02F31E move.w d0, d4 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[4]);                  /* 0x02F320 move.w d4, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 4u));           /* 0x02F322 subq.w #$4, d5 */
L_02F324:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) < 0) goto L_02F33A; /* 0x02F324 tst.b ([$2c, a3], $1) ; 0x02F32C bmi.b $2f33a */
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) { r->pc = 0x02E88Cu; return 0; } /* 0x02F32E tst.b ([$30, a3], $1) ; 0x02F336 bpl.w $2e88c */
L_02F33A:
    CALL(Kk_02ACB4, 0x02ACB4u, 0x02F340u);                           /* 0x02F33A jsr $2acb4.l */
    if ((int16_t)r->d[0] <= (int16_t)r->d[5]) goto L_02F24E;         /* 0x02F340 cmp.w d5, d0 ; 0x02F342 ble.w $2f24e */
    if ((int16_t)r->d[0] <= (int16_t)r->d[4]) goto L_02F356;         /* 0x02F346 cmp.w d4, d0 ; 0x02F348 ble.b $2f356 */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02F34A clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02F354u);                           /* 0x02F34E jsr $2a8a2.l */
L_02F354:
    goto L_02F324;                                                   /* 0x02F354 bra.b $2f324 */
L_02F356:
    r->d[0] = 4u;                                                    /* 0x02F356 moveq #$4, d0 */
    CALL(Kk_02AA22, 0x02AA22u, 0x02F35Eu);                           /* 0x02F358 jsr $2aa22.l */
L_02F35E:
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02F364u);                           /* 0x02F35E jsr $2a8a2.l */
L_02F364:
    if ((int32_t)r->d[7] >= 0) { r->pc = 0x02E88Cu; return 0; }      /* 0x02F364 tst.l d7 ; 0x02F366 bpl.w $2e88c */
    if (rd16(m, r->a[3] + 0x5Cu) == 9u) goto L_02F446;               /* 0x02F36A cmpi.w #$9, $5c(a3) ; 0x02F370 beq.w $2f446 */
    if ((int16_t)rd16(m, r->a[2] + 8u) < 0x60) goto L_02F35E;        /* 0x02F374 cmpi.w #$60, $8(a2) ; 0x02F37A blt.b $2f35e */
    CALL(Kk_02EC66, 0x02EC66u, 0x02F380u);                           /* 0x02F37C jsr $2ec66(pc) */
L_02F380:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02F380 bra.w $2e88c */
L_02F384:
    CALL(Kk_02ACB4, 0x02ACB4u, 0x02F38Au);                           /* 0x02F384 jsr $2acb4.l */
    if ((int16_t)r->d[0] <= 0x80) goto L_02F280;                     /* 0x02F38A cmpi.w #$80, d0 ; 0x02F38E ble.w $2f280 */
    if ((uint16_t)r->d[2] < 0xA8u) goto L_02F280;                    /* 0x02F392 cmpi.w #$a8, d2 ; 0x02F396 bcs.w $2f280 */
    r->d[0] = 0x13u;                                                 /* 0x02F39A moveq #$13, d0 */
    r->d[0] |= 0x50000u;                                             /* 0x02F39C ori.l #$50000, d0 */
    r->d[1] = 0x900030u;                                             /* 0x02F3A2 move.l #$900030, d1 */
    r->d[4] = 0x900050u;                                             /* 0x02F3A8 move.l #$900050, d4 */
    CALL(Kk_02AAB8, 0x02AAB8u, 0x02F3B4u);                           /* 0x02F3AE jsr $2aab8.l */
L_02F3B4:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02F3B4 bra.w $2e88c */
L_02F3B8:
    CALL(Kk_02ADD8, 0x02ADD8u, 0x02F3BEu);                           /* 0x02F3B8 jsr $2add8.l */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                  /* 0x02F3BE move.w d0, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + 0x20u));        /* 0x02F3C0 addi.w #$20, d4 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[4]);                  /* 0x02F3C4 move.w d4, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 4u));           /* 0x02F3C6 subq.w #$4, d5 */
L_02F3C8:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) < 0) goto L_02F3DE; /* 0x02F3C8 tst.b ([$2c, a3], $1) ; 0x02F3D0 bmi.b $2f3de */
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) { r->pc = 0x02E88Cu; return 0; } /* 0x02F3D2 tst.b ([$30, a3], $1) ; 0x02F3DA bpl.w $2e88c */
L_02F3DE:
    CALL(Kk_02ACB4, 0x02ACB4u, 0x02F3E4u);                           /* 0x02F3DE jsr $2acb4.l */
    if ((int16_t)r->d[0] <= (int16_t)r->d[5]) goto L_02F24E;         /* 0x02F3E4 cmp.w d5, d0 ; 0x02F3E6 ble.w $2f24e */
    if ((int16_t)r->d[0] <= (int16_t)r->d[4]) goto L_02F3FA;         /* 0x02F3EA cmp.w d4, d0 ; 0x02F3EC ble.b $2f3fa */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02F3EE clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02F3F8u);                           /* 0x02F3F2 jsr $2a8a2.l */
L_02F3F8:
    goto L_02F3C8;                                                   /* 0x02F3F8 bra.b $2f3c8 */
L_02F3FA:
    if ((uint16_t)r->d[2] < 0xA0u) goto L_02F2BC;                    /* 0x02F3FA cmpi.w #$a0, d2 ; 0x02F3FE bcs.w $2f2bc */
    r->d[0] = 5u;                                                    /* 0x02F402 moveq #$5, d0 */
    CALL(Kk_02AA22, 0x02AA22u, 0x02F40Au);                           /* 0x02F404 jsr $2aa22.l */
L_02F40A:
    CALL(Kk_001FFA, 0x001FFAu, 0x02F40Eu);                           /* 0x02F40A jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02F40E andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) { r->pc = 0x02ECD0u; return 0; }    /* 0x02F412 beq.w $2ecd0 */
L_02F416:
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02F41Cu);                           /* 0x02F416 jsr $2a8a2.l */
L_02F41C:
    if ((int32_t)r->d[7] >= 0) { r->pc = 0x02E88Cu; return 0; }      /* 0x02F41C tst.l d7 ; 0x02F41E bpl.w $2e88c */
    if ((int32_t)rd32(m, r->a[2] + 0x3Cu) >= 0) goto L_02F416;       /* 0x02F422 tst.l $3c(a2) ; 0x02F426 bpl.b $2f416 */
    if (rd16(m, r->a[3] + 0x5Cu) == 9u) goto L_02F446;               /* 0x02F428 cmpi.w #$9, $5c(a3) ; 0x02F42E beq.b $2f446 */
    if ((int16_t)rd16(m, r->a[2] + 8u) > 0x40) goto L_02F416;        /* 0x02F430 cmpi.w #$40, $8(a2) ; 0x02F436 bgt.b $2f416 */
    r->d[0] = set_word(r->d[0], 0x35u);                              /* 0x02F438 move.w #$35, d0 */
    CALL(Kk_02AA3C, 0x02AA3Cu, 0x02F442u);                           /* 0x02F43C jsr $2aa3c.l */
L_02F442:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02F442 bra.w $2e88c */
L_02F446:
    r->d[0] = set_word(r->d[0], 0x34u);                              /* 0x02F446 move.w #$34, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02F44A swap d0 */
    r->d[0] = set_word(r->d[0], 0x13u);                              /* 0x02F44C move.w #$13, d0 */
    r->d[1] = 0x900030u;                                             /* 0x02F450 move.l #$900030, d1 */
    r->d[4] = 0x900050u;                                             /* 0x02F456 move.l #$900050, d4 */
    CALL(Kk_02AAB8, 0x02AAB8u, 0x02F462u);                           /* 0x02F45C jsr $2aab8.l */
L_02F462:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02F462 bra.w $2e88c */
L_02F466:
    CALL(Kk_02ADD8, 0x02ADD8u, 0x02F46Cu);                           /* 0x02F466 jsr $2add8.l */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                  /* 0x02F46C move.w d0, d4 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[4]);                  /* 0x02F46E move.w d4, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 4u));           /* 0x02F470 subq.w #$4, d5 */
L_02F472:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) < 0) goto L_02F488; /* 0x02F472 tst.b ([$2c, a3], $1) ; 0x02F47A bmi.b $2f488 */
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) { r->pc = 0x02E88Cu; return 0; } /* 0x02F47C tst.b ([$30, a3], $1) ; 0x02F484 bpl.w $2e88c */
L_02F488:
    CALL(Kk_02ACB4, 0x02ACB4u, 0x02F48Eu);                           /* 0x02F488 jsr $2acb4.l */
    if ((int16_t)r->d[0] <= (int16_t)r->d[5]) goto L_02F24E;         /* 0x02F48E cmp.w d5, d0 ; 0x02F490 ble.w $2f24e */
    if ((int16_t)r->d[0] <= (int16_t)r->d[4]) goto L_02F4A4;         /* 0x02F494 cmp.w d4, d0 ; 0x02F496 ble.b $2f4a4 */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02F498 clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02F4A2u);                           /* 0x02F49C jsr $2a8a2.l */
L_02F4A2:
    goto L_02F472;                                                   /* 0x02F4A2 bra.b $2f472 */
L_02F4A4:
    if ((uint16_t)r->d[2] > 0xC0u) goto L_02F356;                    /* 0x02F4A4 cmpi.w #$c0, d2 ; 0x02F4A8 bhi.w $2f356 */
    r->d[0] = 5u;                                                    /* 0x02F4AC moveq #$5, d0 */
    CALL(Kk_02AA22, 0x02AA22u, 0x02F4B4u);                           /* 0x02F4AE jsr $2aa22.l */
L_02F4B4:
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02F4BAu);                           /* 0x02F4B4 jsr $2a8a2.l */
L_02F4BA:
    if ((int32_t)r->d[7] >= 0) { r->pc = 0x02E88Cu; return 0; }      /* 0x02F4BA tst.l d7 ; 0x02F4BC bpl.w $2e88c */
    if (rd16(m, r->a[3] + 0x5Cu) == 9u) goto L_02F446;               /* 0x02F4C0 cmpi.w #$9, $5c(a3) ; 0x02F4C6 beq.w $2f446 */
    if ((int32_t)rd32(m, r->a[2] + 0x3Cu) >= 0) goto L_02F4B4;       /* 0x02F4CA tst.l $3c(a2) ; 0x02F4CE bpl.b $2f4b4 */
    if ((int16_t)rd16(m, r->a[2] + 8u) > 0x42) goto L_02F4B4;        /* 0x02F4D0 cmpi.w #$42, $8(a2) ; 0x02F4D6 bgt.b $2f4b4 */
    CALL(Kk_02ECB8, 0x02ECB8u, 0x02F4DCu);                           /* 0x02F4D8 jsr $2ecb8(pc) */
L_02F4DC:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02F4DC bra.w $2e88c */
}
