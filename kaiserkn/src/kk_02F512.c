/* ROM 0x02F512: AI task segment: draw PRNG word via Kk_001FFA, pick action 4 or 5,
 * and call 0x02AA22 (stores A2+0x58=D0.w, D1=7) which yields 1 frame at 0x000A86 via 0x02A8A2. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02F512(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02F522u: goto L_02F522;
    case 0x02F530u: goto L_02F530;
    case 0x02F542u: goto L_02F542;
    case 0x02F54Eu: goto L_02F54E;
    default: break;
    }
    CALL(Kk_001FFA, 0x001FFAu, 0x02F516u);                           /* 0x02F512 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));           /* 0x02F516 andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 4u));           /* 0x02F51A addq.w #$4, d0 */
    CALL(Kk_02AA22, 0x02AA22u, 0x02F522u);                           /* 0x02F51C jsr $2aa22.l */
L_02F522:
    if ((int16_t)rd16(m, r->a[2] + 8u) >= 0x50) goto L_02F538;       /* 0x02F522 cmpi.w #$50, $8(a2) ; 0x02F528 bge.b $2f538 */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02F530u);                           /* 0x02F52A jsr $2a8a2.l */
L_02F530:
    if ((int32_t)r->d[7] >= 0) { r->pc = 0x02E88Cu; return 0; }      /* 0x02F530 tst.l d7 ; 0x02F532 bpl.w $2e88c */
    goto L_02F522;                                                   /* 0x02F536 bra.b $2f522 */
L_02F538:
    r->d[0] = set_word(r->d[0], 0x2Cu);                              /* 0x02F538 move.w #$2c, d0 */
    CALL(Kk_02A9E0, 0x02A9E0u, 0x02F542u);                           /* 0x02F53C jsr $2a9e0.l */
L_02F542:
    if ((int32_t)r->d[7] >= 0) { r->pc = 0x02E88Cu; return 0; }      /* 0x02F542 tst.l d7 ; 0x02F544 bpl.w $2e88c */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02F54Eu);                           /* 0x02F548 jsr $2a8a2.l */
L_02F54E:
    goto L_02F542;                                                   /* 0x02F54E bra.b $2f542 */
}
