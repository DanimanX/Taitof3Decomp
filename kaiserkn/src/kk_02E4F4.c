/* ROM 0x02E4F4: AI distance/state handler that rolls 0x02AE04 (setting A2+0x11E from 0x02E84E on miss), then dispatches to 0x02AA3C, 0x02A96A, or 0x02A770+0x02A8A2 and exits to 0x02D4D8 or yields at 0x000A86. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02E4F4(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x02E83Eu: goto L_02E83E;                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02E514u: goto L_02E514;
    case 0x02E538u: goto L_02E538;
    case 0x02E550u: goto L_02E550;
    case 0x02E566u: goto L_02E566;
    case 0x02E582u: goto L_02E582;
    case 0x02E5B0u: goto L_02E5B0;
    default: break;
    }
    CALL(Kk_02AE04, 0x02AE04u, 0x02E4FAu);                           /* 0x02E4F4 jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) goto L_02E83E;                      /* 0x02E4FA beq.w $2e83e */
    if ((uint16_t)r->d[2] <= 0x75u) goto L_02E554;                   /* 0x02E4FE cmpi.w #$75, d2 ; 0x02E502 bls.b $2e554 */
    if ((uint16_t)r->d[2] > 0xA0u) goto L_02E514;                    /* 0x02E504 cmpi.w #$a0, d2 ; 0x02E508 bhi.b $2e514 */
    r->d[0] = set_word(r->d[0], 6u);                                 /* 0x02E50A move.w #$6, d0 */
    CALL(Kk_02AA3C, 0x02AA3Cu, 0x02E514u);                           /* 0x02E50E jsr $2aa3c.l */
L_02E514:
    if (rd16(m, r->a[3] + 0x5Cu) != 5u) { r->pc = 0x02D4D8u; return 0; } /* 0x02E514 cmpi.w #$5, $5c(a3) ; 0x02E51A bne.w $2d4d8 */
    CALL(Kk_001FFA, 0x001FFAu, 0x02E522u);                           /* 0x02E51E jsr $1ffa.w */
    if ((int16_t)r->d[0] < 0) goto L_02E53C;                         /* 0x02E522 bmi.b $2e53c */
    if (rd16(m, rd32(m, r->a[2] + 0x2Cu) + 0x58u) != 0u) goto L_02E53C; /* 0x02E524 tst.w ([$2c, a2], $58) ; 0x02E52C bne.b $2e53c */
    r->d[0] = set_word(r->d[0], 0x42u);                              /* 0x02E52E move.w #$42, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02E538u);                           /* 0x02E532 jsr $2a96a.l */
L_02E538:
    r->pc = 0x02D4D8u; return 0;                                     /* 0x02E538 bra.w $2d4d8 */
L_02E53C:
    if (rd16(m, rd32(m, r->a[2] + 0x30u) + 0x5Au) != 0u) goto L_02E58E; /* 0x02E53C tst.w ([$30, a2], $5a) ; 0x02E544 bne.b $2e58e */
    r->d[0] = set_word(r->d[0], 0x47u);                              /* 0x02E546 move.w #$47, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02E550u);                           /* 0x02E54A jsr $2a96a.l */
L_02E550:
    r->pc = 0x02D4D8u; return 0;                                     /* 0x02E550 bra.w $2d4d8 */
L_02E554:
    if (rd16(m, r->a[3] + 0x56u) == 4u) goto L_02E56A;               /* 0x02E554 cmpi.w #$4, $56(a3) ; 0x02E55A beq.b $2e56a */
L_02E55C:
    r->d[0] = set_word(r->d[0], 0x1Du);                              /* 0x02E55C move.w #$1d, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02E566u);                           /* 0x02E560 jsr $2a96a.l */
L_02E566:
    r->pc = 0x02D4D8u; return 0;                                     /* 0x02E566 bra.w $2d4d8 */
L_02E56A:
    if (rd16(m, r->a[3] + 0x5Cu) != 5u) goto L_02E55C;               /* 0x02E56A cmpi.w #$5, $5c(a3) ; 0x02E570 bne.b $2e55c */
    CALL(Kk_02A770, 0x02A770u, 0x02E578u);                           /* 0x02E572 jsr $2a770.l */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02E578 clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02E582u);                           /* 0x02E57C jsr $2a8a2.l */
L_02E582:
    if (rd16(m, rd32(m, r->a[2] + 0x30u) + 0x5Au) == 0u) goto L_02E53C; /* 0x02E582 tst.w ([$30, a2], $5a) ; 0x02E58A beq.b $2e53c */
    goto L_02E56A;                                                   /* 0x02E58C bra.b $2e56a */
L_02E58E:
    if (rd16(m, r->a[3] + 0x5Cu) != 5u) { r->pc = 0x02D4D8u; return 0; } /* 0x02E58E cmpi.w #$5, $5c(a3) ; 0x02E594 bne.w $2d4d8 */
    if ((uint16_t)r->d[2] <= 0x75u) goto L_02E56A;                   /* 0x02E598 cmpi.w #$75, d2 ; 0x02E59C bls.b $2e56a */
    CALL(Kk_02A770, 0x02A770u, 0x02E5A4u);                           /* 0x02E59E jsr $2a770.l */
    wr16(m, r->a[2] + 0x58u, 1u);                                    /* 0x02E5A4 move.w #$1, $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02E5B0u);                           /* 0x02E5AA jsr $2a8a2.l */
L_02E5B0:
    goto L_02E58E;                                                   /* 0x02E5B0 bra.b $2e58e */
L_02E83E:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));         /* 0x02E83E move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x02E842 add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x02E84Eu + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x02E844 move.w $2e84e(pc, d0.w), $11e(a2) */
    r->pc = 0x02D4D8u; return 0;                                     /* 0x02E84A bra.w $2d4d8 */
}
