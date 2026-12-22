/* ROM 0x02FA7C: AI decision handler: check chance via Kk_02AE04 (on miss set cooldown A2+0x11E from table 0x02FDA0 and exit to 0x02E88C), else dispatch by distance D2.w (<=0x70, >0x70) and opponent state A3+0x58 into Kk_02A96A / 0x02ED28 / 0x02FA60. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02FA7C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02FAB4u: goto L_02FAB4;
    case 0x02FAC2u: goto L_02FAC2;
    case 0x02FAE8u: goto L_02FAE8;
    case 0x02FAF6u: goto L_02FAF6;
    default: break;
    }
    CALL(Kk_02AE04, 0x02AE04u, 0x02FA82u);                           /* 0x02FA7C jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) goto L_02FD90;                      /* 0x02FA82 beq.w $2fd90 */
    if ((uint16_t)r->d[2] <= 0x70u) goto L_02FAD2;                   /* 0x02FA86 cmpi.w #$70, d2 ; 0x02FA8A bls.b $2fad2 */
    if (rd16(m, r->a[3] + 0x58u) == 0x1Cu) goto L_02FAC6;            /* 0x02FA8C cmpi.w #$1c, $58(a3) ; 0x02FA92 beq.b $2fac6 */
    if ((uint16_t)r->d[2] < 0x94u) goto L_02FAB8;                    /* 0x02FA94 cmpi.w #$94, d2 ; 0x02FA98 bcs.b $2fab8 */
    CALL(Kk_001FFA, 0x001FFAu, 0x02FA9Eu);                           /* 0x02FA9A jsr $1ffa.w */
    if ((int16_t)r->d[0] < 0) goto L_02FAB8;                         /* 0x02FA9E bmi.b $2fab8 */
L_02FAA0:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) < 0) goto L_02FAB8; /* 0x02FAA0 tst.b ([$2c, a3], $1) ; 0x02FAA8 bmi.b $2fab8 */
    r->d[0] = set_word(r->d[0], 0x30u);                              /* 0x02FAAA move.w #$30, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02FAB4u);                           /* 0x02FAAE jsr $2a96a.l */
L_02FAB4:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02FAB4 bra.w $2e88c */
L_02FAB8:
    r->d[0] = set_word(r->d[0], 0x38u);                              /* 0x02FAB8 move.w #$38, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02FAC2u);                           /* 0x02FABC jsr $2a96a.l */
L_02FAC2:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02FAC2 bra.w $2e88c */
L_02FAC6:
    CALL(Kk_001FFA, 0x001FFAu, 0x02FACAu);                           /* 0x02FAC6 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02FACA andi.w #$3, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_02FAA0;                      /* 0x02FACE bne.b $2faa0 */
    goto L_02FAEC;                                                   /* 0x02FAD0 bra.b $2faec */
L_02FAD2:
    CALL(Kk_001FFA, 0x001FFAu, 0x02FAD6u);                           /* 0x02FAD2 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02FAD6 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_02FAEC;                      /* 0x02FADA beq.b $2faec */
    if ((uint16_t)r->d[0] != 3u) { r->pc = 0x02FA60u; return 0; }    /* 0x02FADC cmpi.w #$3, d0 ; 0x02FAE0 bne.w $2fa60 */
    CALL(Kk_02ED28, 0x02ED28u, 0x02FAE8u);                           /* 0x02FAE4 jsr $2ed28(pc) */
L_02FAE8:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02FAE8 bra.w $2e88c */
L_02FAEC:
    r->d[0] = set_word(r->d[0], 0x1Au);                              /* 0x02FAEC move.w #$1a, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02FAF6u);                           /* 0x02FAF0 jsr $2a96a.l */
L_02FAF6:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02FAF6 bra.w $2e88c */
L_02FD90:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));         /* 0x02FD90 move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x02FD94 add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x02FDA0u + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x02FD96 move.w $2fda0(pc, d0.w), $11e(a2) */
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02FD9C bra.w $2e88c */
}
