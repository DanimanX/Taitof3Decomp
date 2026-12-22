/* ROM 0x02B174: CPU fighter picks an action (random) and starts it */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02B174(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02B1B6u: goto L_02B1B6;
    case 0x02B1D0u: goto L_02B1D0;
    case 0x02B1DCu: goto L_02B1DC;
    default: break;
    }
    r->a[4] = rd32(m, r->a[7]);                                      /* 0x02B174 movem.l (a7)+, a4 */
    r->a[7] += 4u;
    if ((int8_t)rd8(m, rd32(m, r->a[2] + 0x2Cu) + 1u) < 0) goto L_02B1D2; /* 0x02B178 tst.b ([$2c, a2], $1) ; 0x02B180 bmi.b $2b1d2 */
    if ((int8_t)rd8(m, rd32(m, r->a[2] + 0x30u) + 1u) < 0) goto L_02B1D2; /* 0x02B182 tst.b ([$30, a2], $1) ; 0x02B18A bmi.b $2b1d2 */
L_02B18C:
    if ((int8_t)rd8(m, r->a[5] + 0x1398u) > 0) goto L_02B1B8;        /* 0x02B18C tst.b $1398(a5) ; 0x02B190 bgt.b $2b1b8 */
    if (rd16(m, r->a[5] + 0x13A6u) == 1u) goto L_02B1B8;             /* 0x02B192 cmpi.w #$1, $13a6(a5) ; 0x02B198 beq.b $2b1b8 */
    if ((int16_t)rd16(m, r->a[2] + 0x60u) > 0x22) goto L_02B1B8;     /* 0x02B19A cmpi.w #$22, $60(a2) ; 0x02B1A0 bgt.b $2b1b8 */
    CALL(Kk_001FFA, 0x001FFAu, 0x02B1A6u);                           /* 0x02B1A2 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFu));         /* 0x02B1A6 andi.w #$f, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_02B1B8;                      /* 0x02B1AA bne.b $2b1b8 */
    r->d[0] = set_word(r->d[0], 0x42u);                              /* 0x02B1AC move.w #$42, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02B1B6u);                           /* 0x02B1B0 jsr $2a96a.l */
L_02B1B6:
    r->pc = r->a[4];                                                 /* 0x02B1B6 jmp (a4) */
    return 0;
L_02B1B8:
    CALL(Kk_001FFA, 0x001FFAu, 0x02B1BCu);                           /* 0x02B1B8 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));           /* 0x02B1BC andi.w #$7, d0 */
    if ((int16_t)r->d[0] >= 5) goto L_02B18C;                        /* 0x02B1C0 cmpi.w #$5, d0 ; 0x02B1C4 bge.b $2b18c */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x2Eu));        /* 0x02B1C6 addi.w #$2e, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02B1D0u);                           /* 0x02B1CA jsr $2a96a.l */
L_02B1D0:
    r->pc = r->a[4];                                                 /* 0x02B1D0 jmp (a4) */
    return 0;
L_02B1D2:
    r->d[0] = set_word(r->d[0], 0xCu);                               /* 0x02B1D2 move.w #$c, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02B1DCu);                           /* 0x02B1D6 jsr $2a96a.l */
L_02B1DC:
    r->d[0] = 0u;                                                    /* 0x02B1DC moveq #$0, d0 */
    r->pc = r->a[4];                                                 /* 0x02B1DE jmp (a4) */
    return 0;
}
