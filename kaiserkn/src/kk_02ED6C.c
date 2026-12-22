/* ROM 0x02ED6C: AI projectile/opponent reaction handler; rolls Kk_02AE04, resets SP from A2+0x120, checks distance/flags/projectile delta (Kk_02ACB4) and PRNG (Kk_001FFA), dispatches to 0x02A902, 0x02ED28, 0x02A8A2, 0x02A9E0, 0x02ECD0, or 0x02E88C. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02ED6C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02EDC6u: goto L_02EDC6;
    case 0x02EDDAu: goto L_02EDDA;
    case 0x02EDF8u: goto L_02EDF8;
    case 0x02EE04u: goto L_02EE04;
    default: break;
    }
    CALL(Kk_02AE04, 0x02AE04u, 0x02ED72u);                           /* 0x02ED6C jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) { r->pc = 0x02E88Cu; return 0; }    /* 0x02ED72 beq.w $2e88c */
    r->a[7] = rd32(m, r->a[2] + 0x120u);                             /* 0x02ED76 movea.l $120(a2), a7 */
    if ((int32_t)r->d[7] < 0) goto L_02EDDE;                         /* 0x02ED7A tst.l d7 ; 0x02ED7C bmi.w $2edde */
    if ((uint16_t)r->d[2] > 0x5Cu) { r->pc = 0x02E88Cu; return 0; }  /* 0x02ED80 cmpi.w #$5c, d2 ; 0x02ED84 bhi.w $2e88c */
    CALL(Kk_02ACB4, 0x02ACB4u, 0x02ED8Eu);                           /* 0x02ED88 jsr $2acb4.l */
    if ((int16_t)r->d[0] > 0xA0) goto L_02ED9A;                      /* 0x02ED8E cmpi.w #$a0, d0 ; 0x02ED92 bgt.b $2ed9a */
    if ((int16_t)r->d[0] >= 0) { r->pc = 0x02E88Cu; return 0; }      /* 0x02ED94 tst.w d0 ; 0x02ED96 bpl.w $2e88c */
L_02ED9A:
    if ((int32_t)r->d[6] < 0) goto L_02EDCA;                         /* 0x02ED9A tst.l d6 ; 0x02ED9C bmi.b $2edca */
    if ((r->d[6] & 0x4000000u) != 0u) goto L_02EDCA;                 /* 0x02ED9E btst.b #$1a, d6 ; 0x02EDA2 bne.b $2edca */
    if ((uint16_t)r->d[2] > 0x40u) goto L_02EDCA;                    /* 0x02EDA4 cmpi.w #$40, d2 ; 0x02EDA8 bhi.b $2edca */
    r->d[0] = set_byte(r->d[0], 0xFBu);                              /* 0x02EDAA move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 1u) == 0u) goto L_02EDBA;          /* 0x02EDAE btst.b #$0, $c(a2) ; 0x02EDB4 beq.b $2edba */
    r->d[0] = set_byte(r->d[0], 0xF7u);                              /* 0x02EDB6 move.b #$f7, d0 */
L_02EDBA:
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02EDBA swap d0 */
    r->d[0] = set_word(r->d[0], 9u);                                 /* 0x02EDBC move.w #$9, d0 */
    push_long(m, r, 0x02EDC6u);                                      /* 0x02EDC0 jsr $2a902.l */
    r->pc = 0x02A902u; return 0;
L_02EDC6:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02EDC6 bra.w $2e88c */
L_02EDCA:
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[2] + 1u)));    /* 0x02EDCA move.b $1(a2), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] & 3u));            /* 0x02EDCE andi.b #$3, d0 */
    if ((uint8_t)r->d[0] != 0u) { r->pc = 0x02E88Cu; return 0; }     /* 0x02EDD2 bne.w $2e88c */
    push_long(m, r, 0x02EDDAu);                                      /* 0x02EDD6 jsr $2ed28(pc) */
    r->pc = 0x02ED28u; return 0;
L_02EDDA:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02EDDA bra.w $2e88c */
L_02EDDE:
    CALL(Kk_001FFA, 0x001FFAu, 0x02EDE2u);                           /* 0x02EDDE jsr $1ffa.w */
    if ((int16_t)r->d[0] < 0) goto L_02EE08;                         /* 0x02EDE2 bmi.b $2ee08 */
    if ((int16_t)rd16(m, r->a[2] + 8u) >= 0x4C) goto L_02EDFA;       /* 0x02EDE4 cmpi.w #$4c, $8(a2) ; 0x02EDEA bge.b $2edfa */
    if ((int32_t)r->d[7] >= 0) { r->pc = 0x02E88Cu; return 0; }      /* 0x02EDEC tst.l d7 ; 0x02EDEE bpl.w $2e88c */
    push_long(m, r, 0x02EDF8u);                                      /* 0x02EDF2 jsr $2a8a2.l */
    r->pc = 0x02A8A2u; return 0;
L_02EDF8:
    goto L_02EDDE;                                                   /* 0x02EDF8 bra.b $2edde */
L_02EDFA:
    r->d[0] = set_word(r->d[0], 0x2Cu);                              /* 0x02EDFA move.w #$2c, d0 */
    push_long(m, r, 0x02EE04u);                                      /* 0x02EDFE jsr $2a9e0.l */
    r->pc = 0x02A9E0u; return 0;
L_02EE04:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02EE04 bra.w $2e88c */
L_02EE08:
    r->pc = 0x02ECD0u; return 0;                                     /* 0x02EE08 bra.w $2ecd0 */
}
