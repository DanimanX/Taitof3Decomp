/* ROM 0x02C41E: AI range/state handler: roll Kk_02AE04 (else 0x02C068), reset SP from A2+0x120,
 * handle negative D7 via Kk_001FFA and 0x02A8A2/0x02A9E0, or check D2/Kk_02ACB4/D6 and dispatch
 * to Kk_02A902, Kk_02A96A, or 0x02C068. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02C41E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02C482u: goto L_02C482;
    case 0x02C498u: goto L_02C498;
    case 0x02C4B6u: goto L_02C4B6;
    case 0x02C4C2u: goto L_02C4C2;
    case 0x02C4D8u: goto L_02C4D8;
    case 0x02C4EAu: goto L_02C4EA;
    default: break;
    }
    CALL(Kk_02AE04, 0x02AE04u, 0x02C424u);                           /* 0x02C41E jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) { r->pc = 0x02C068u; return 0; }    /* 0x02C424 beq.w $2c068 */
    r->a[7] = rd32(m, r->a[2] + 0x120u);                             /* 0x02C428 movea.l $120(a2), a7 */
    if ((int32_t)r->d[7] < 0) goto L_02C49C;                         /* 0x02C42C tst.l d7 ; 0x02C42E bmi.w $2c49c */
    if ((int16_t)r->d[2] < 0) { r->pc = 0x02C068u; return 0; }       /* 0x02C432 tst.w d2 ; 0x02C434 bmi.w $2c068 */
    if ((uint16_t)r->d[2] > 0x4Cu) { r->pc = 0x02C068u; return 0; }  /* 0x02C438 cmpi.w #$4c, d2 ; 0x02C43C bhi.w $2c068 */
    CALL(Kk_02ACB4, 0x02ACB4u, 0x02C446u);                           /* 0x02C440 jsr $2acb4.l */
    if ((int16_t)r->d[0] > 0xA0) goto L_02C452;                      /* 0x02C446 cmpi.w #$a0, d0 ; 0x02C44A bgt.b $2c452 */
    if ((int16_t)r->d[0] >= 0) { r->pc = 0x02C068u; return 0; }      /* 0x02C44C tst.w d0 ; 0x02C44E bpl.w $2c068 */
L_02C452:
    if ((int32_t)r->d[6] < 0) goto L_02C486;                         /* 0x02C452 tst.l d6 ; 0x02C454 bmi.b $2c486 */
    if ((r->d[6] & 0x4000000u) != 0u) { r->pc = 0x02C068u; return 0; } /* 0x02C456 btst.b #$1a, d6 ; 0x02C45A bne.w $2c068 */
    if ((uint16_t)r->d[2] > 0x40u) { r->pc = 0x02C068u; return 0; }  /* 0x02C45E cmpi.w #$40, d2 ; 0x02C462 bhi.w $2c068 */
    r->d[0] = set_byte(r->d[0], 0xFBu);                              /* 0x02C466 move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 1u) == 0u) goto L_02C476;          /* 0x02C46A btst.b #$0, $c(a2) ; 0x02C470 beq.b $2c476 */
    r->d[0] = set_byte(r->d[0], 0xF7u);                              /* 0x02C472 move.b #$f7, d0 */
L_02C476:
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02C476 swap d0 */
    r->d[0] = set_word(r->d[0], 0x18u);                              /* 0x02C478 move.w #$18, d0 */
    CALL(Kk_02A902, 0x02A902u, 0x02C482u);                           /* 0x02C47C jsr $2a902.l */
L_02C482:
    r->pc = 0x02C068u; return 0;                                     /* 0x02C482 bra.w $2c068 */
L_02C486:
    CALL(Kk_001FFA, 0x001FFAu, 0x02C48Au);                           /* 0x02C486 jsr $1ffa.w */
    if ((int16_t)r->d[0] < 0) { r->pc = 0x02C068u; return 0; }       /* 0x02C48A bmi.w $2c068 */
    r->d[0] = set_word(r->d[0], 0x34u);                              /* 0x02C48E move.w #$34, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02C498u);                           /* 0x02C492 jsr $2a96a.l */
L_02C498:
    r->pc = 0x02C068u; return 0;                                     /* 0x02C498 bra.w $2c068 */
L_02C49C:
    CALL(Kk_001FFA, 0x001FFAu, 0x02C4A0u);                           /* 0x02C49C jsr $1ffa.w */
    if ((int16_t)r->d[0] < 0) goto L_02C4C6;                         /* 0x02C4A0 bmi.b $2c4c6 */
    if ((int16_t)rd16(m, r->a[2] + 8u) >= 0x4C) goto L_02C4B8;       /* 0x02C4A2 cmpi.w #$4c, $8(a2) ; 0x02C4A8 bge.b $2c4b8 */
    if ((int32_t)r->d[7] >= 0) { r->pc = 0x02C068u; return 0; }      /* 0x02C4AA tst.l d7 ; 0x02C4AC bpl.w $2c068 */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02C4B6u);                           /* 0x02C4B0 jsr $2a8a2.l */
L_02C4B6:
    goto L_02C49C;                                                   /* 0x02C4B6 bra.b $2c49c */
L_02C4B8:
    r->d[0] = set_word(r->d[0], 0x2Cu);                              /* 0x02C4B8 move.w #$2c, d0 */
    CALL(Kk_02A9E0, 0x02A9E0u, 0x02C4C2u);                           /* 0x02C4BC jsr $2a9e0.l */
L_02C4C2:
    r->pc = 0x02C068u; return 0;                                     /* 0x02C4C2 bra.w $2c068 */
L_02C4C6:
    if ((int32_t)r->d[7] >= 0) { r->pc = 0x02C068u; return 0; }      /* 0x02C4C6 tst.l d7 ; 0x02C4C8 bpl.w $2c068 */
    if ((uint16_t)r->d[2] <= 0x50u) goto L_02C4DA;                   /* 0x02C4CC cmpi.w #$50, d2 ; 0x02C4D0 bls.b $2c4da */
L_02C4D2:
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02C4D8u);                           /* 0x02C4D2 jsr $2a8a2.l */
L_02C4D8:
    goto L_02C4C6;                                                   /* 0x02C4D8 bra.b $2c4c6 */
L_02C4DA:
    if ((uint16_t)r->d[3] > 0x30u) goto L_02C4D2;                    /* 0x02C4DA cmpi.w #$30, d3 ; 0x02C4DE bhi.b $2c4d2 */
    r->d[0] = set_word(r->d[0], 0x23u);                              /* 0x02C4E0 move.w #$23, d0 */
    CALL(Kk_02A9E0, 0x02A9E0u, 0x02C4EAu);                           /* 0x02C4E4 jsr $2a9e0.l */
L_02C4EA:
    r->pc = 0x02C068u; return 0;                                     /* 0x02C4EA bra.w $2c068 */
}
