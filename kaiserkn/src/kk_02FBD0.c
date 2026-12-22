/* ROM 0x02FBD0: AI check via Kk_02AE04; on miss set cooldown A2+0x11E from table 0x02FDA0 and exit to 0x02E88C, else branch to Kk_02F1E8 when D2.w > 0x68 and A3+0x62 > 6. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02FBD0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02F2BAu: goto L_02F2BA;
    case 0x02FC0Au: goto L_02FC0A;
    case 0x02FC14u: goto L_02FC14;
    case 0x02FC22u: goto L_02FC22;
    default: break;
    }
    CALL(Kk_02AE04, 0x02AE04u, 0x02FBD6u);                           /* 0x02FBD0 jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) goto L_02FD90;                      /* 0x02FBD6 beq.w $2fd90 */
    if ((uint16_t)r->d[2] <= 0x68u) goto L_02FC18;                   /* 0x02FBDA cmpi.w #$68, d2 ; 0x02FBDE bls.b $2fc18 */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 6) goto L_02F1E8;        /* 0x02FBE0 cmpi.w #$6, $62(a3) ; 0x02FBE6 bgt.w $2f1e8 */
    wr8(m, r->a[2] + 0x67u, 0xFDu);                                  /* 0x02FBEA move.b #$fd, $67(a2) */
    r->d[0] = 0x13u;                                                 /* 0x02FBF0 moveq #$13, d0 */
    r->d[0] |= 0x50000u;                                             /* 0x02FBF2 ori.l #$50000, d0 */
    r->d[1] = 0x900030u;                                             /* 0x02FBF8 move.l #$900030, d1 */
    r->d[4] = 0x900050u;                                             /* 0x02FBFE move.l #$900050, d4 */
    CALL(Kk_02AAB8, 0x02AAB8u, 0x02FC0Au);                           /* 0x02FC04 jsr $2aab8.l */
L_02FC0A:
    r->d[0] = set_word(r->d[0], 0x1Du);                              /* 0x02FC0A move.w #$1d, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02FC14u);                           /* 0x02FC0E jsr $2a96a.l */
L_02FC14:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02FC14 bra.w $2e88c */
L_02FC18:
    r->d[0] = set_word(r->d[0], 0x1Au);                              /* 0x02FC18 move.w #$1a, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02FC22u);                           /* 0x02FC1C jsr $2a96a.l */
L_02FC22:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02FC22 bra.w $2e88c */
L_02FD90:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));         /* 0x02FD90 move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x02FD94 add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x02FDA0u + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x02FD96 move.w $2fda0(pc, d0.w), $11e(a2) */
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02FD9C bra.w $2e88c */
L_02F1E8:
    CALL(Kk_001FFA, 0x001FFAu, 0x02F1ECu);                           /* 0x02F1E8 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFu));        /* 0x02F1EC andi.w #$ff, d0 */
    r->a[0] = 0x02F0A4u;                                             /* 0x02F1F0 lea.l $2f0a4(pc), a0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x13BEu));         /* 0x02F1F4 move.w $13be(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)r->d[1] >> 3));  /* 0x02F1F8 asr.w #$3, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 3u));           /* 0x02F1FA andi.w #$3, d1 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[5] + 0x13BCu));         /* 0x02F1FE move.w $13bc(a5), d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));      /* 0x02F202 add.w d4, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));      /* 0x02F204 add.w d4, d4 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[4]));      /* 0x02F206 add.w d4, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));      /* 0x02F208 add.w d1, d1 */
L_02F20A:
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[1]))); /* 0x02F20A sub.w (a0, d1.w), d0 */
    if ((uint16_t)r->d[0] > 0xFFFFu - rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[1])) goto L_02F216; /* 0x02F20E bcs.b $2f216 */
    r->a[0] = r->a[0] + 0x24u;                                       /* 0x02F210 lea.l $24(a0), a0 */
    goto L_02F20A;                                                   /* 0x02F214 bra.b $2f20a */
L_02F216:
    r->a[0] = rd32(m, r->a[0] + 0x20u);                              /* 0x02F216 movea.l $20(a0), a0 */
    r->pc = r->a[0];                                                 /* 0x02F21A jmp (a0) */
    if (r->pc == 0x02F280u) goto L_02F280;
    return 0;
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
    if ((int16_t)r->d[0] <= (int16_t)r->d[5]) { r->pc = 0x02F24Eu; return 0; } /* 0x02F2A8 cmp.w d5, d0 ; 0x02F2AA ble.b $2f24e */
    if ((int16_t)r->d[0] <= (int16_t)r->d[4]) { r->pc = 0x02F2BCu; return 0; } /* 0x02F2AC cmp.w d4, d0 ; 0x02F2AE ble.b $2f2bc */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02F2B0 clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02F2BAu);                           /* 0x02F2B4 jsr $2a8a2.l */
L_02F2BA:
    goto L_02F28C;                                                   /* 0x02F2BA bra.b $2f28c */
}
