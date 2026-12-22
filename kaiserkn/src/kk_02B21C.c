/* ROM 0x02B21C: CPU fighter close/air action handler; gates on Kk_02AE04, checks range/flags via Kk_02ACB4 and Kk_001FFA, and starts an action (yielding via 0x02A8A2/0x02A902/0x02A96A/0x02A9E0 -> 0x000A86). */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02B21C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02B280u: goto L_02B280;
    case 0x02B28Eu: goto L_02B28E;
    case 0x02B2ACu: goto L_02B2AC;
    case 0x02B2B8u: goto L_02B2B8;
    case 0x02B2CEu: goto L_02B2CE;
    case 0x02B2E0u: goto L_02B2E0;
    case 0x02B2E4u: goto L_02B2E4;          /* entered by a branch from another fragment */
    case 0x02B2F6u: goto L_02B2F6;
    case 0x02B316u: goto L_02B316;
    case 0x02B326u: goto L_02B326;
    case 0x02B346u: goto L_02B346;
    case 0x02B350u: goto L_02B350;
    case 0x02B35Eu: goto L_02B35E;
    case 0x02B36Eu: goto L_02B36E;
    case 0x02B37Eu: goto L_02B37E;
    case 0x02B39Cu: goto L_02B39C;
    default: break;
    }
    CALL(Kk_02AE04, 0x02AE04u, 0x02B222u);                           /* 0x02B21C jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) { r->pc = 0x02AE64u; return 0; }    /* 0x02B222 beq.w $2ae64 */
    r->a[7] = rd32(m, r->a[2] + 0x120u);                             /* 0x02B226 movea.l $120(a2), a7 */
    if ((int32_t)r->d[7] < 0) goto L_02B292;                         /* 0x02B22A tst.l d7 ; 0x02B22C bmi.w $2b292 */
    if ((int16_t)r->d[2] < 0) { r->pc = 0x02AE64u; return 0; }       /* 0x02B230 tst.w d2 ; 0x02B232 bmi.w $2ae64 */
    if ((uint16_t)r->d[2] > 0x58u) { r->pc = 0x02AE64u; return 0; }  /* 0x02B236 cmpi.w #$58, d2 ; 0x02B23A bhi.w $2ae64 */
    CALL(Kk_02ACB4, 0x02ACB4u, 0x02B244u);                           /* 0x02B23E jsr $2acb4.l */
    if ((int16_t)r->d[0] > 0xA0) goto L_02B250;                      /* 0x02B244 cmpi.w #$a0, d0 ; 0x02B248 bgt.b $2b250 */
    if ((int16_t)r->d[0] >= 0) { r->pc = 0x02AE64u; return 0; }      /* 0x02B24A tst.w d0 ; 0x02B24C bpl.w $2ae64 */
L_02B250:
    if ((int32_t)r->d[6] < 0) goto L_02B284;                         /* 0x02B250 tst.l d6 ; 0x02B252 bmi.b $2b284 */
    if ((r->d[6] & 0x4000000u) != 0u) { r->pc = 0x02AE64u; return 0; } /* 0x02B254 btst.b #$1a, d6 ; 0x02B258 bne.w $2ae64 */
    if ((uint16_t)r->d[2] > 0x40u) { r->pc = 0x02AE64u; return 0; }  /* 0x02B25C cmpi.w #$40, d2 ; 0x02B260 bhi.w $2ae64 */
    r->d[0] = set_byte(r->d[0], 0xFBu);                              /* 0x02B264 move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 1u) == 0u) goto L_02B274;          /* 0x02B268 btst.b #$0, $c(a2) ; 0x02B26E beq.b $2b274 */
    r->d[0] = set_byte(r->d[0], 0xF7u);                              /* 0x02B270 move.b #$f7, d0 */
L_02B274:
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02B274 swap d0 */
    r->d[0] = set_word(r->d[0], 8u);                                 /* 0x02B276 move.w #$8, d0 */
    CALL(Kk_02A902, 0x02A902u, 0x02B280u);                           /* 0x02B27A jsr $2a902.l */
L_02B280:
    r->pc = 0x02AE64u; return 0;                                     /* 0x02B280 bra.w $2ae64 */
L_02B284:
    r->d[0] = set_word(r->d[0], 0x41u);                              /* 0x02B284 move.w #$41, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02B28Eu);                           /* 0x02B288 jsr $2a96a.l */
L_02B28E:
    r->pc = 0x02AE64u; return 0;                                     /* 0x02B28E bra.w $2ae64 */
L_02B292:
    CALL(Kk_001FFA, 0x001FFAu, 0x02B296u);                           /* 0x02B292 jsr $1ffa.w */
    if ((int16_t)r->d[0] < 0) goto L_02B2BC;                         /* 0x02B296 bmi.b $2b2bc */
    if ((int16_t)rd16(m, r->a[2] + 8u) >= 0x4C) goto L_02B2AE;       /* 0x02B298 cmpi.w #$4c, $8(a2) ; 0x02B29E bge.b $2b2ae */
    if ((int32_t)r->d[7] >= 0) { r->pc = 0x02AE64u; return 0; }      /* 0x02B2A0 tst.l d7 ; 0x02B2A2 bpl.w $2ae64 */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02B2ACu);                           /* 0x02B2A6 jsr $2a8a2.l */
L_02B2AC:
    goto L_02B292;                                                   /* 0x02B2AC bra.b $2b292 */
L_02B2AE:
    r->d[0] = set_word(r->d[0], 0x2Cu);                              /* 0x02B2AE move.w #$2c, d0 */
    CALL(Kk_02A9E0, 0x02A9E0u, 0x02B2B8u);                           /* 0x02B2B2 jsr $2a9e0.l */
L_02B2B8:
    r->pc = 0x02AE64u; return 0;                                     /* 0x02B2B8 bra.w $2ae64 */
L_02B2BC:
    if ((int32_t)r->d[7] >= 0) { r->pc = 0x02AE64u; return 0; }      /* 0x02B2BC tst.l d7 ; 0x02B2BE bpl.w $2ae64 */
    if ((uint16_t)r->d[2] <= 0x50u) goto L_02B2D0;                   /* 0x02B2C2 cmpi.w #$50, d2 ; 0x02B2C6 bls.b $2b2d0 */
L_02B2C8:
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02B2CEu);                           /* 0x02B2C8 jsr $2a8a2.l */
L_02B2CE:
    goto L_02B2BC;                                                   /* 0x02B2CE bra.b $2b2bc */
L_02B2D0:
    if ((uint16_t)r->d[3] > 0x30u) goto L_02B2C8;                    /* 0x02B2D0 cmpi.w #$30, d3 ; 0x02B2D4 bhi.b $2b2c8 */
    r->d[0] = set_word(r->d[0], 0x23u);                              /* 0x02B2D6 move.w #$23, d0 */
    CALL(Kk_02A9E0, 0x02A9E0u, 0x02B2E0u);                           /* 0x02B2DA jsr $2a9e0.l */
L_02B2E0:
    r->pc = 0x02AE64u; return 0;                                     /* 0x02B2E0 bra.w $2ae64 */
L_02B2E4:
    if (rd16(m, r->a[3] + 0x5Au) == 0xFu) goto L_02B2F8;             /* 0x02B2E4 cmpi.w #$f, $5a(a3) ; 0x02B2EA beq.b $2b2f8 */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02B2EC clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02B2F6u);                           /* 0x02B2F0 jsr $2a8a2.l */
L_02B2F6:
    goto L_02B2E4;                                                   /* 0x02B2F6 bra.b $2b2e4 */
L_02B2F8:
    CALL(Kk_02AE04, 0x02AE04u, 0x02B2FEu);                           /* 0x02B2F8 jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) goto L_02B362;                      /* 0x02B2FE beq.w $2b362 */
    if ((uint16_t)r->d[2] == 0x88u) goto L_02B326;                   /* 0x02B302 cmpi.w #$88, d2 ; 0x02B306 beq.b $2b326 */
    if ((uint16_t)r->d[2] < 0x88u) goto L_02B31A;                    /* 0x02B308 bcs.b $2b31a */
    r->d[0] = 0x1000088u;                                            /* 0x02B30A move.l #$1000088, d0 */
    CALL(Kk_02AC2E, 0x02AC2Eu, 0x02B316u);                           /* 0x02B310 jsr $2ac2e.l */
L_02B316:
    goto L_02B326;                                                   /* 0x02B316 bra.w $2b326 */
L_02B31A:
    r->d[0] = 0x1000088u;                                            /* 0x02B31A move.l #$1000088, d0 */
    CALL(Kk_02AC20, 0x02AC20u, 0x02B326u);                           /* 0x02B320 jsr $2ac20.l */
L_02B326:
    if (rd16(m, r->a[3] + 0x5Au) != 0xFu) { r->pc = 0x02AE64u; return 0; } /* 0x02B326 cmpi.w #$f, $5a(a3) ; 0x02B32C bne.w $2ae64 */
    r->d[0] = set_word(r->d[0], 5u);                                 /* 0x02B330 move.w #$5, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02B334 swap d0 */
    r->d[0] = set_word(r->d[0], 0x15u);                              /* 0x02B336 move.w #$15, d0 */
    r->d[1] = 0x600038u;                                             /* 0x02B33A move.l #$600038, d1 */
    CALL(Kk_02AA50, 0x02AA50u, 0x02B346u);                           /* 0x02B340 jsr $2aa50.l */
L_02B346:
    r->d[0] = set_word(r->d[0], 0xDu);                               /* 0x02B346 move.w #$d, d0 */
    CALL(Kk_02A998, 0x02A998u, 0x02B350u);                           /* 0x02B34A jsr $2a998.l */
L_02B350:
    if (r->d[0] == 0u) { r->pc = 0x02AE64u; return 0; }              /* 0x02B350 beq.w $2ae64 */
    r->d[0] = set_word(r->d[0], 0x33u);                              /* 0x02B354 move.w #$33, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02B35Eu);                           /* 0x02B358 jsr $2a96a.l */
L_02B35E:
    r->pc = 0x02AE64u; return 0;                                     /* 0x02B35E bra.w $2ae64 */
L_02B362:
    r->d[0] = 0x1000040u;                                            /* 0x02B362 move.l #$1000040, d0 */
    CALL(Kk_02AC2E, 0x02AC2Eu, 0x02B36Eu);                           /* 0x02B368 jsr $2ac2e.l */
L_02B36E:
    if ((r->d[6] & 0x4000000u) == 0u) goto L_02B380;                 /* 0x02B36E btst.b #$1a, d6 ; 0x02B372 beq.b $2b380 */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02B374 clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02B37Eu);                           /* 0x02B378 jsr $2a8a2.l */
L_02B37E:
    goto L_02B36E;                                                   /* 0x02B37E bra.b $2b36e */
L_02B380:
    r->d[0] = set_byte(r->d[0], 0xFBu);                              /* 0x02B380 move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 1u) == 0u) goto L_02B390;          /* 0x02B384 btst.b #$0, $c(a2) ; 0x02B38A beq.b $2b390 */
    r->d[0] = set_byte(r->d[0], 0xF7u);                              /* 0x02B38C move.b #$f7, d0 */
L_02B390:
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02B390 swap d0 */
    r->d[0] = set_word(r->d[0], 0x18u);                              /* 0x02B392 move.w #$18, d0 */
    CALL(Kk_02A902, 0x02A902u, 0x02B39Cu);                           /* 0x02B396 jsr $2a902.l */
L_02B39C:
    r->pc = 0x02AE64u; return 0;                                     /* 0x02B39C bra.w $2ae64 */
}
