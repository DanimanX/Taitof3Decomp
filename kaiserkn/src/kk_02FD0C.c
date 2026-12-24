/* ROM 0x02FD0C: AI aggression check via Kk_02AE04; on miss set cooldown A2+0x11E from table 0x02FDA0 and exit to 0x02E88C. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02FD0C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x02FD90u: goto L_02FD90;                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02FD52u: goto L_02FD52;
    case 0x02FD72u: goto L_02FD72;
    case 0x02FD7Au: goto L_02FD7A;
    case 0x02FD88u: goto L_02FD88;
    default: break;
    }
    CALL(Kk_02AE04, 0x02AE04u, 0x02FD12u);                           /* 0x02FD0C jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) goto L_02FD90;                      /* 0x02FD12 beq.w $2fd90 */
    if (rd16(m, r->a[3] + 0x1Au) != 0u) goto L_02FD76;               /* 0x02FD16 tst.w $1a(a3) ; 0x02FD1A bne.b $2fd76 */
    if ((int32_t)r->d[6] < 0) goto L_02FD7E;                         /* 0x02FD1C tst.l d6 ; 0x02FD1E bmi.w $2fd7e */
    if ((r->d[6] & 0x4000000u) != 0u) goto L_02FD7E;                 /* 0x02FD22 btst.b #$1a, d6 ; 0x02FD26 bne.b $2fd7e */
    if ((int8_t)rd8(m, r->a[5] + 0x1398u) > 0) goto L_02FD56;        /* 0x02FD28 tst.b $1398(a5) ; 0x02FD2C bgt.b $2fd56 */
    if (rd16(m, r->a[5] + 0x13A6u) == 1u) goto L_02FD56;             /* 0x02FD2E cmpi.w #$1, $13a6(a5) ; 0x02FD34 beq.b $2fd56 */
    if ((int16_t)rd16(m, r->a[2] + 0x60u) > 0x22) goto L_02FD56;     /* 0x02FD36 cmpi.w #$22, $60(a2) ; 0x02FD3C bgt.b $2fd56 */
    CALL(Kk_001FFA, 0x001FFAu, 0x02FD42u);                           /* 0x02FD3E jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFu));         /* 0x02FD42 andi.w #$f, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_02FD56;                      /* 0x02FD46 bne.b $2fd56 */
    r->d[0] = set_word(r->d[0], 0x46u);                              /* 0x02FD48 move.w #$46, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02FD52u);                           /* 0x02FD4C jsr $2a96a.l */
L_02FD52:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02FD52 bra.w $2e88c */
L_02FD56:
    r->d[0] = set_byte(r->d[0], 0xF7u);                              /* 0x02FD56 move.b #$f7, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 1u) == 0u) goto L_02FD66;          /* 0x02FD5A btst.b #$0, $c(a2) ; 0x02FD60 beq.b $2fd66 */
    r->d[0] = set_byte(r->d[0], 0xFBu);                              /* 0x02FD62 move.b #$fb, d0 */
L_02FD66:
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02FD66 swap d0 */
    r->d[0] = set_word(r->d[0], 9u);                                 /* 0x02FD68 move.w #$9, d0 */
    CALL(Kk_02A902, 0x02A902u, 0x02FD72u);                           /* 0x02FD6C jsr $2a902.l */
L_02FD72:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02FD72 bra.w $2e88c */
L_02FD76:
    CALL(Kk_02ED28, 0x02ED28u, 0x02FD7Au);                           /* 0x02FD76 jsr $2ed28(pc) */
L_02FD7A:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02FD7A bra.w $2e88c */
L_02FD7E:
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02FD7E clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02FD88u);                           /* 0x02FD82 jsr $2a8a2.l */
L_02FD88:
    if ((int32_t)r->d[6] >= 0) { r->pc = 0x02E88Cu; return 0; }      /* 0x02FD88 tst.l d6 ; 0x02FD8A bpl.w $2e88c */
    goto L_02FD7E;                                                   /* 0x02FD8E bra.b $2fd7e */
L_02FD90:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));         /* 0x02FD90 move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x02FD94 add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x02FDA0u + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x02FD96 move.w $2fda0(pc, d0.w), $11e(a2) */
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02FD9C bra.w $2e88c */
}
