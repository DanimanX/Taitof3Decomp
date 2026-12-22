/* ROM 0x02D102: AI aggressiveness check via Kk_02AE04; on miss, update A2+0x11E from difficulty table 0x02D49A and exit to 0x02C068. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02D102(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02D172u: goto L_02D172;
    case 0x02D184u: goto L_02D184;
    case 0x02D194u: goto L_02D194;
    case 0x02D1A8u: goto L_02D1A8;
    case 0x02D1B6u: goto L_02D1B6;
    case 0x02D1CCu: goto L_02D1CC;
    case 0x02D1DAu: goto L_02D1DA;
    case 0x02D204u: goto L_02D204;
    case 0x02D212u: goto L_02D212;
    case 0x02D226u: goto L_02D226;
    default: break;
    }
    CALL(Kk_02AE04, 0x02AE04u, 0x02D108u);                           /* 0x02D102 jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) goto L_02D48A;                      /* 0x02D108 beq.w $2d48a */
    if ((uint16_t)r->d[2] <= 0x40u) goto L_02D1D0;                   /* 0x02D10C cmpi.w #$40, d2 ; 0x02D110 bls.w $2d1d0 */
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) < 0) goto L_02D1BA; /* 0x02D114 tst.b ([$2c, a3], $1) ; 0x02D11C bmi.w $2d1ba */
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) < 0) goto L_02D1BA; /* 0x02D120 tst.b ([$30, a3], $1) ; 0x02D128 bmi.w $2d1ba */
    if ((uint16_t)r->d[2] > 0xB0u) goto L_02D1DE;                    /* 0x02D12C cmpi.w #$b0, d2 ; 0x02D130 bhi.w $2d1de */
    CALL(Kk_001FFA, 0x001FFAu, 0x02D138u);                           /* 0x02D134 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02D138 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_02D198;                      /* 0x02D13C beq.b $2d198 */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 6) goto L_02D198;        /* 0x02D13E cmpi.w #$6, $62(a3) ; 0x02D144 bgt.b $2d198 */
    wr8(m, r->a[2] + 0x67u, 0xFDu);                                  /* 0x02D146 move.b #$fd, $67(a2) */
    CALL(Kk_001FFA, 0x001FFAu, 0x02D150u);                           /* 0x02D14C jsr $1ffa.w */
    r->d[0] &= 1u;                                                   /* 0x02D150 andi.l #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x22u));        /* 0x02D156 addi.w #$22, d0 */
    r->d[0] |= 0x50000u;                                             /* 0x02D15A ori.l #$50000, d0 */
    r->d[1] = 0x900030u;                                             /* 0x02D160 move.l #$900030, d1 */
    r->d[4] = 0x900050u;                                             /* 0x02D166 move.l #$900050, d4 */
    CALL(Kk_02AAB8, 0x02AAB8u, 0x02D172u);                           /* 0x02D16C jsr $2aab8.l */
L_02D172:
    if ((uint16_t)r->d[2] > 0x68u) { r->pc = 0x02C068u; return 0; }  /* 0x02D172 cmpi.w #$68, d2 ; 0x02D176 bhi.w $2c068 */
    r->d[0] = set_word(r->d[0], 0x1Cu);                              /* 0x02D17A move.w #$1c, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02D184u);                           /* 0x02D17E jsr $2a96a.l */
L_02D184:
    CALL(Kk_001FFA, 0x001FFAu, 0x02D188u);                           /* 0x02D184 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02D188 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] != 0u) { r->pc = 0x02C068u; return 0; }    /* 0x02D18C bne.w $2c068 */
    CALL(Kk_02C3B6, 0x02C3B6u, 0x02D194u);                           /* 0x02D190 jsr $2c3b6(pc) */
L_02D194:
    r->pc = 0x02C068u; return 0;                                     /* 0x02D194 bra.w $2c068 */
L_02D198:
    CALL(Kk_001FFA, 0x001FFAu, 0x02D19Cu);                           /* 0x02D198 jsr $1ffa.w */
    if ((int16_t)r->d[0] < 0) goto L_02D1AC;                         /* 0x02D19C bmi.b $2d1ac */
    r->d[0] = set_word(r->d[0], 0x40u);                              /* 0x02D19E move.w #$40, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02D1A8u);                           /* 0x02D1A2 jsr $2a96a.l */
L_02D1A8:
    r->pc = 0x02C068u; return 0;                                     /* 0x02D1A8 bra.w $2c068 */
L_02D1AC:
    r->d[0] = set_word(r->d[0], 0x3Cu);                              /* 0x02D1AC move.w #$3c, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02D1B6u);                           /* 0x02D1B0 jsr $2a96a.l */
L_02D1B6:
    r->pc = 0x02C068u; return 0;                                     /* 0x02D1B6 bra.w $2c068 */
L_02D1BA:
    if ((uint16_t)r->d[2] <= 0x78u) goto L_02D1D0;                   /* 0x02D1BA cmpi.w #$78, d2 ; 0x02D1BE bls.b $2d1d0 */
    if (rd16(m, r->a[3] + 0x56u) == 3u) goto L_02D1AC;               /* 0x02D1C0 cmpi.w #$3, $56(a3) ; 0x02D1C6 beq.b $2d1ac */
    CALL(Kk_02C3B6, 0x02C3B6u, 0x02D1CCu);                           /* 0x02D1C8 jsr $2c3b6(pc) */
L_02D1CC:
    r->pc = 0x02C068u; return 0;                                     /* 0x02D1CC bra.w $2c068 */
L_02D1D0:
    r->d[0] = set_word(r->d[0], 0x33u);                              /* 0x02D1D0 move.w #$33, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02D1DAu);                           /* 0x02D1D4 jsr $2a96a.l */
L_02D1DA:
    r->pc = 0x02C068u; return 0;                                     /* 0x02D1DA bra.w $2c068 */
L_02D1DE:
    if (rd16(m, r->a[3] + 0x56u) == 3u) goto L_02D1F0;               /* 0x02D1DE cmpi.w #$3, $56(a3) ; 0x02D1E4 beq.b $2d1f0 */
    CALL(Kk_001FFA, 0x001FFAu, 0x02D1EAu);                           /* 0x02D1E6 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02D1EA andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_02D208;                      /* 0x02D1EE beq.b $2d208 */
L_02D1F0:
    if ((int8_t)rd8(m, rd32(m, r->a[2] + 0x2Cu) + 1u) < 0) goto L_02D216; /* 0x02D1F0 tst.b ([$2c, a2], $1) ; 0x02D1F8 bmi.b $2d216 */
    r->d[0] = set_word(r->d[0], 0x30u);                              /* 0x02D1FA move.w #$30, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02D204u);                           /* 0x02D1FE jsr $2a96a.l */
L_02D204:
    r->pc = 0x02C068u; return 0;                                     /* 0x02D204 bra.w $2c068 */
L_02D208:
    r->d[0] = set_word(r->d[0], 0x3Cu);                              /* 0x02D208 move.w #$3c, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02D212u);                           /* 0x02D20C jsr $2a96a.l */
L_02D212:
    r->pc = 0x02C068u; return 0;                                     /* 0x02D212 bra.w $2c068 */
L_02D216:
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02D216 clr.w $58(a2) */
    CALL(Kk_02A770, 0x02A770u, 0x02D220u);                           /* 0x02D21A jsr $2a770.l */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02D226u);                           /* 0x02D220 jsr $2a8a2.l */
L_02D226:
    r->pc = 0x02C068u; return 0;                                     /* 0x02D226 bra.w $2c068 */
L_02D48A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));         /* 0x02D48A move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x02D48E add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x02D49Au + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x02D490 move.w $2d49a(pc, d0.w), $11e(a2) */
    r->pc = 0x02C068u; return 0;                                     /* 0x02D496 bra.w $2c068 */
}
