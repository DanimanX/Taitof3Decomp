/* ROM 0x02BCE2: roll AI aggressiveness via Kk_02AE04; on miss update A2+0x11E from difficulty table at 0x02C02A and exit to 0x02AE64. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02BCE2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02BD52u: goto L_02BD52;
    case 0x02BD64u: goto L_02BD64;
    case 0x02BD72u: goto L_02BD72;
    case 0x02BD80u: goto L_02BD80;
    case 0x02BD94u: goto L_02BD94;
    case 0x02BDA2u: goto L_02BDA2;
    default: break;
    }
    CALL(Kk_02AE04, 0x02AE04u, 0x02BCE8u);                           /* 0x02BCE2 jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) goto L_02C01A;                      /* 0x02BCE8 beq.w $2c01a */
    if ((uint16_t)r->d[2] <= 0x40u) goto L_02BD8A;                   /* 0x02BCEC cmpi.w #$40, d2 ; 0x02BCF0 bls.w $2bd8a */
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) < 0) goto L_02BD84; /* 0x02BCF4 tst.b ([$2c, a3], $1) ; 0x02BCFC bmi.w $2bd84 */
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) < 0) goto L_02BD84; /* 0x02BD00 tst.b ([$30, a3], $1) ; 0x02BD08 bmi.w $2bd84 */
    if ((uint16_t)r->d[2] > 0xB0u) goto L_02BD98;                    /* 0x02BD0C cmpi.w #$b0, d2 ; 0x02BD10 bhi.w $2bd98 */
    CALL(Kk_001FFA, 0x001FFAu, 0x02BD18u);                           /* 0x02BD14 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02BD18 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_02BD76;                      /* 0x02BD1C beq.b $2bd76 */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 6) goto L_02BD76;        /* 0x02BD1E cmpi.w #$6, $62(a3) ; 0x02BD24 bgt.b $2bd76 */
    wr8(m, r->a[2] + 0x67u, 0xFDu);                                  /* 0x02BD26 move.b #$fd, $67(a2) */
    CALL(Kk_001FFA, 0x001FFAu, 0x02BD30u);                           /* 0x02BD2C jsr $1ffa.w */
    r->d[0] &= 1u;                                                   /* 0x02BD30 andi.l #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x22u));        /* 0x02BD36 addi.w #$22, d0 */
    r->d[0] |= 0x50000u;                                             /* 0x02BD3A ori.l #$50000, d0 */
    r->d[1] = 0x900030u;                                             /* 0x02BD40 move.l #$900030, d1 */
    r->d[4] = 0x900050u;                                             /* 0x02BD46 move.l #$900050, d4 */
    CALL(Kk_02AAB8, 0x02AAB8u, 0x02BD52u);                           /* 0x02BD4C jsr $2aab8.l */
L_02BD52:
    if ((uint16_t)r->d[2] > 0x68u) { r->pc = 0x02AE64u; return 0; }  /* 0x02BD52 cmpi.w #$68, d2 ; 0x02BD56 bhi.w $2ae64 */
    r->d[0] = set_word(r->d[0], 0x1Cu);                              /* 0x02BD5A move.w #$1c, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02BD64u);                           /* 0x02BD5E jsr $2a96a.l */
L_02BD64:
    CALL(Kk_001FFA, 0x001FFAu, 0x02BD68u);                           /* 0x02BD64 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02BD68 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_02BD76;                      /* 0x02BD6C bne.b $2bd76 */
    CALL(Kk_02B174, 0x02B174u, 0x02BD72u);                           /* 0x02BD6E jsr $2b174(pc) */
L_02BD72:
    r->pc = 0x02AE64u; return 0;                                     /* 0x02BD72 bra.w $2ae64 */
L_02BD76:
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02BD76 clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02BD80u);                           /* 0x02BD7A jsr $2a8a2.l */
L_02BD80:
    r->pc = 0x02AE64u; return 0;                                     /* 0x02BD80 bra.w $2ae64 */
L_02BD84:
    if ((uint16_t)r->d[2] > 0x78u) goto L_02BD76;                    /* 0x02BD84 cmpi.w #$78, d2 ; 0x02BD88 bhi.b $2bd76 */
L_02BD8A:
    r->d[0] = set_word(r->d[0], 0x40u);                              /* 0x02BD8A move.w #$40, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02BD94u);                           /* 0x02BD8E jsr $2a96a.l */
L_02BD94:
    r->pc = 0x02AE64u; return 0;                                     /* 0x02BD94 bra.w $2ae64 */
L_02BD98:
    r->d[0] = set_word(r->d[0], 0x32u);                              /* 0x02BD98 move.w #$32, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02BDA2u);                           /* 0x02BD9C jsr $2a96a.l */
L_02BDA2:
    r->pc = 0x02AE64u; return 0;                                     /* 0x02BDA2 bra.w $2ae64 */
L_02C01A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));         /* 0x02C01A move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x02C01E add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x02C02Au + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x02C020 move.w $2c02a(pc, d0.w), $11e(a2) */
    r->pc = 0x02AE64u; return 0;                                     /* 0x02C026 bra.w $2ae64 */
}
