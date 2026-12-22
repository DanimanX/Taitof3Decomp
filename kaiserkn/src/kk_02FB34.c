/* ROM 0x02FB34: AI decision handler: check chance via Kk_02AE04 (on miss set cooldown A2+0x11E from table 0x02FDA0 and exit to 0x02E88C), else dispatch by distance D2.w (<=0x70, 0x71..0xA0, >0xA0) into 0x02AA22/0x02A96A/0x02A8A2 (yielding at 0x000A86) or exit to 0x02E88C. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02FB34(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02FB54u: goto L_02FB54;
    case 0x02FB5Au: goto L_02FB5A;
    case 0x02FB6Cu: goto L_02FB6C;
    case 0x02FB8Eu: goto L_02FB8E;
    case 0x02FB9Cu: goto L_02FB9C;
    case 0x02FBB6u: goto L_02FBB6;
    case 0x02FBCEu: goto L_02FBCE;
    default: break;
    }
    CALL(Kk_02AE04, 0x02AE04u, 0x02FB3Au);                           /* 0x02FB34 jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) goto L_02FD90;                      /* 0x02FB3A beq.w $2fd90 */
    if ((uint16_t)r->d[2] <= 0x70u) goto L_02FB9E;                   /* 0x02FB3E cmpi.w #$70, d2 ; 0x02FB42 bls.b $2fb9e */
    if ((uint16_t)r->d[2] > 0xA0u) goto L_02FB70;                    /* 0x02FB44 cmpi.w #$a0, d2 ; 0x02FB48 bhi.b $2fb70 */
    r->d[0] = set_word(r->d[0], 6u);                                 /* 0x02FB4A move.w #$6, d0 */
    CALL(Kk_02AA22, 0x02AA22u, 0x02FB54u);                           /* 0x02FB4E jsr $2aa22.l */
L_02FB54:
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02FB5Au);                           /* 0x02FB54 jsr $2a8a2.l */
L_02FB5A:
    if ((int32_t)r->d[7] >= 0) { r->pc = 0x02E88Cu; return 0; }      /* 0x02FB5A tst.l d7 ; 0x02FB5C bpl.w $2e88c */
    if ((int16_t)rd16(m, r->a[2] + 8u) < 0x48) goto L_02FB54;        /* 0x02FB60 cmpi.w #$48, $8(a2) ; 0x02FB66 blt.b $2fb54 */
    CALL(Kk_02EC66, 0x02EC66u, 0x02FB6Cu);                           /* 0x02FB68 jsr $2ec66(pc) */
L_02FB6C:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02FB6C bra.w $2e88c */
L_02FB70:
    if (rd16(m, r->a[3] + 0x5Cu) != 5u) { r->pc = 0x02E88Cu; return 0; } /* 0x02FB70 cmpi.w #$5, $5c(a3) ; 0x02FB76 bne.w $2e88c */
    if ((int8_t)rd8(m, rd32(m, r->a[2] + 0x2Cu) + 1u) < 0) goto L_02FB92; /* 0x02FB7A tst.b ([$2c, a2], $1) ; 0x02FB82 bmi.b $2fb92 */
    r->d[0] = set_word(r->d[0], 0x30u);                              /* 0x02FB84 move.w #$30, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02FB8Eu);                           /* 0x02FB88 jsr $2a96a.l */
L_02FB8E:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02FB8E bra.w $2e88c */
L_02FB92:
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02FB92 clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02FB9Cu);                           /* 0x02FB96 jsr $2a8a2.l */
L_02FB9C:
    goto L_02FB70;                                                   /* 0x02FB9C bra.b $2fb70 */
L_02FB9E:
    if (rd16(m, r->a[3] + 0x56u) == 4u) goto L_02FBBA;               /* 0x02FB9E cmpi.w #$4, $56(a3) ; 0x02FBA4 beq.b $2fbba */
    CALL(Kk_001FFA, 0x001FFAu, 0x02FBAAu);                           /* 0x02FBA6 jsr $1ffa.w */
    if ((int16_t)r->d[0] < 0) goto L_02FB70;                         /* 0x02FBAA bmi.b $2fb70 */
    r->d[0] = set_word(r->d[0], 0x1Fu);                              /* 0x02FBAC move.w #$1f, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02FBB6u);                           /* 0x02FBB0 jsr $2a96a.l */
L_02FBB6:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02FBB6 bra.w $2e88c */
L_02FBBA:
    if (rd16(m, r->a[3] + 0x5Cu) != 5u) { r->pc = 0x02E88Cu; return 0; } /* 0x02FBBA cmpi.w #$5, $5c(a3) ; 0x02FBC0 bne.w $2e88c */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02FBC4 clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02FBCEu);                           /* 0x02FBC8 jsr $2a8a2.l */
L_02FBCE:
    goto L_02FBBA;                                                   /* 0x02FBCE bra.b $2fbba */
L_02FD90:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));         /* 0x02FD90 move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x02FD94 add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x02FDA0u + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x02FD96 move.w $2fda0(pc, d0.w), $11e(a2) */
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02FD9C bra.w $2e88c */
}
