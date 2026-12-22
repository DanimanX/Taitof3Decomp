/* ROM 0x02CE2C: */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02CE2C(const f3mem_t *m, f3regs_t *r)
{
    /* Original segments end at the wait call. A resumed segment runs through the next yield. */
    const int resumed = r->pc == 0x02CEC2u;
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02CE54u: goto L_02CE54;
    case 0x02CE60u: goto L_02CE60;
    case 0x02CE88u: goto L_02CE88;
    case 0x02CE8Cu: goto L_02CE8C;          /* entered by a branch from another fragment */
    case 0x02CEACu: goto L_02CEAC;
    case 0x02CEBCu: goto L_02CEBC;
    case 0x02CEC2u: goto L_02CEC2;
    default: break;
    }
L_02CE2C:
    if (rd16(m, r->a[3] + 0x34u) == 0u) goto L_02CE96;               /* 0x02CE2C tst.w $34(a3) ; 0x02CE30 beq.b $2ce96 */
L_02CE32:
    if ((int32_t)r->d[6] >= 0) goto L_02CE64;                        /* 0x02CE32 tst.l d6 ; 0x02CE34 bpl.w $2ce64 */
    if ((uint16_t)r->d[2] > 0x40u) goto L_02CE44;                    /* 0x02CE38 cmpi.w #$40, d2 ; 0x02CE3C bhi.b $2ce44 */
    if ((int16_t)r->d[3] <= 0x50) goto L_02CE56;                     /* 0x02CE3E cmpi.w #$50, d3 ; 0x02CE42 ble.b $2ce56 */
L_02CE44:
    CALL(Kk_02A770, 0x02A770u, 0x02CE4Au);                           /* 0x02CE44 jsr $2a770.l */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02CE4A clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02CE54u);                           /* 0x02CE4E jsr $2a8a2.l */
L_02CE54:
    goto L_02CE32;                                                   /* 0x02CE54 bra.b $2ce32 */
L_02CE56:
    r->d[0] = set_word(r->d[0], 0x34u);                              /* 0x02CE56 move.w #$34, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02CE60u);                           /* 0x02CE5A jsr $2a96a.l */
L_02CE60:
    r->pc = 0x02C068u; return 0;                                     /* 0x02CE60 bra.w $2c068 */
L_02CE64:
    if ((uint16_t)r->d[2] > 0x44u) { r->pc = 0x02C068u; return 0; }  /* 0x02CE64 cmpi.w #$44, d2 ; 0x02CE68 bhi.w $2c068 */
    r->d[0] = set_byte(r->d[0], 0xFBu);                              /* 0x02CE6C move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 1u) == 0u) goto L_02CE7C;          /* 0x02CE70 btst.b #$0, $c(a2) ; 0x02CE76 beq.b $2ce7c */
    r->d[0] = set_byte(r->d[0], 0xF7u);                              /* 0x02CE78 move.b #$f7, d0 */
L_02CE7C:
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02CE7C swap d0 */
    r->d[0] = set_word(r->d[0], 8u);                                 /* 0x02CE7E move.w #$8, d0 */
    CALL(Kk_02A902, 0x02A902u, 0x02CE88u);                           /* 0x02CE82 jsr $2a902.l */
L_02CE88:
    r->pc = 0x02C068u; return 0;                                     /* 0x02CE88 bra.w $2c068 */
L_02CE8C:
    CALL(Kk_001FFA, 0x001FFAu, 0x02CE90u);                           /* 0x02CE8C jsr $1ffa.w */
    if ((int16_t)r->d[0] < 0) { r->pc = 0x02CBFAu; return 0; }       /* 0x02CE90 bmi.w $2cbfa */
    goto L_02CE2C;                                                   /* 0x02CE94 bra.b $2ce2c */
L_02CE96:
    if ((int16_t)r->d[3] < 0x35) goto L_02CEB0;                      /* 0x02CE96 cmpi.w #$35, d3 ; 0x02CE9A blt.b $2ceb0 */
    if ((int16_t)r->d[3] > 0x50) goto L_02CEB0;                      /* 0x02CE9C cmpi.w #$50, d3 ; 0x02CEA0 bgt.b $2ceb0 */
    r->d[0] = set_word(r->d[0], 0x37u);                              /* 0x02CEA2 move.w #$37, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02CEACu);                           /* 0x02CEA6 jsr $2a96a.l */
L_02CEAC:
    r->pc = 0x02C068u; return 0;                                     /* 0x02CEAC bra.w $2c068 */
L_02CEB0:
    if ((int32_t)r->d[6] >= 0) { r->pc = 0x02C068u; return 0; }      /* 0x02CEB0 tst.l d6 ; 0x02CEB2 bpl.w $2c068 */
    CALL(Kk_02A770, 0x02A770u, 0x02CEBCu);                           /* 0x02CEB6 jsr $2a770.l */
    if (!resumed) { r->pc = 0x02CEBCu; return 0; }
L_02CEBC:
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02CEC2u);                           /* 0x02CEBC jsr $2a8a2.l */
L_02CEC2:
    goto L_02CE96;                                                   /* 0x02CEC2 bra.b $2ce96 */
}
