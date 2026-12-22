/* ROM 0x02E3E0: AI decision routine checking Kk_02AE04, distance D2, opponent A3+0x58, PRNG Kk_001FFA, and sub-object flags; dispatches to Kk_02A96A (yields at 0x000A86), Kk_02A770 + 0x02A8A2 (yields at 0x000A86), 0x02E83E, or 0x02E3C4. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02E3E0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02E418u: goto L_02E418;
    case 0x02E43Eu: goto L_02E43E;
    case 0x02E482u: goto L_02E482;
    case 0x02E4A8u: goto L_02E4A8;
    case 0x02E4BCu: goto L_02E4BC;
    default: break;
    }
    CALL(Kk_02AE04, 0x02AE04u, 0x02E3E6u);                           /* 0x02E3E0 jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) { r->pc = 0x02E83Eu; return 0; }    /* 0x02E3E6 beq.w $2e83e */
    if ((uint16_t)r->d[2] <= 0x70u) goto L_02E44E;                   /* 0x02E3EA cmpi.w #$70, d2 ; 0x02E3EE bls.b $2e44e */
    if (rd16(m, r->a[3] + 0x58u) == 0x1Cu) goto L_02E442;            /* 0x02E3F0 cmpi.w #$1c, $58(a3) ; 0x02E3F6 beq.b $2e442 */
    if ((uint16_t)r->d[2] < 0x94u) goto L_02E41C;                    /* 0x02E3F8 cmpi.w #$94, d2 ; 0x02E3FC bcs.b $2e41c */
    CALL(Kk_001FFA, 0x001FFAu, 0x02E402u);                           /* 0x02E3FE jsr $1ffa.w */
    if ((int16_t)r->d[0] < 0) goto L_02E41C;                         /* 0x02E402 bmi.b $2e41c */
L_02E404:
    if (rd16(m, rd32(m, r->a[2] + 0x30u) + 0x5Au) != 0u) goto L_02E41C; /* 0x02E404 tst.w ([$30, a2], $5a) ; 0x02E40C bne.b $2e41c */
    r->d[0] = set_word(r->d[0], 0x43u);                              /* 0x02E40E move.w #$43, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02E418u);                           /* 0x02E412 jsr $2a96a.l */
L_02E418:
    r->pc = 0x02D4D8u; return 0;                                     /* 0x02E418 bra.w $2d4d8 */
L_02E41C:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) < 0) goto L_02E4AC; /* 0x02E41C tst.b ([$2c, a3], $1) ; 0x02E424 bmi.w $2e4ac */
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) < 0) goto L_02E4AC; /* 0x02E428 tst.b ([$30, a3], $1) ; 0x02E430 bmi.w $2e4ac */
    r->d[0] = set_word(r->d[0], 0x2Eu);                              /* 0x02E434 move.w #$2e, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02E43Eu);                           /* 0x02E438 jsr $2a96a.l */
L_02E43E:
    r->pc = 0x02D4D8u; return 0;                                     /* 0x02E43E bra.w $2d4d8 */
L_02E442:
    CALL(Kk_001FFA, 0x001FFAu, 0x02E446u);                           /* 0x02E442 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02E446 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_02E404;                      /* 0x02E44A bne.b $2e404 */
    goto L_02E486;                                                   /* 0x02E44C bra.b $2e486 */
L_02E44E:
    CALL(Kk_001FFA, 0x001FFAu, 0x02E452u);                           /* 0x02E44E jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02E452 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_02E486;                      /* 0x02E456 beq.b $2e486 */
    if ((uint16_t)r->d[0] != 3u) { r->pc = 0x02E3C4u; return 0; }    /* 0x02E458 cmpi.w #$3, d0 ; 0x02E45C bne.w $2e3c4 */
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) < 0) goto L_02E4AC; /* 0x02E460 tst.b ([$2c, a3], $1) ; 0x02E468 bmi.w $2e4ac */
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) < 0) goto L_02E4AC; /* 0x02E46C tst.b ([$30, a3], $1) ; 0x02E474 bmi.w $2e4ac */
    r->d[0] = set_word(r->d[0], 0x2Eu);                              /* 0x02E478 move.w #$2e, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02E482u);                           /* 0x02E47C jsr $2a96a.l */
L_02E482:
    r->pc = 0x02D4D8u; return 0;                                     /* 0x02E482 bra.w $2d4d8 */
L_02E486:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) < 0) goto L_02E4AC; /* 0x02E486 tst.b ([$2c, a3], $1) ; 0x02E48E bmi.w $2e4ac */
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) < 0) goto L_02E4AC; /* 0x02E492 tst.b ([$30, a3], $1) ; 0x02E49A bmi.w $2e4ac */
    r->d[0] = set_word(r->d[0], 0x39u);                              /* 0x02E49E move.w #$39, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02E4A8u);                           /* 0x02E4A2 jsr $2a96a.l */
L_02E4A8:
    r->pc = 0x02D4D8u; return 0;                                     /* 0x02E4A8 bra.w $2d4d8 */
L_02E4AC:
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02E4AC clr.w $58(a2) */
    CALL(Kk_02A770, 0x02A770u, 0x02E4B6u);                           /* 0x02E4B0 jsr $2a770.l */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02E4BCu);                           /* 0x02E4B6 jsr $2a8a2.l */
L_02E4BC:
    r->pc = 0x02D4D8u; return 0;                                     /* 0x02E4BC bra.w $2d4d8 */
}
