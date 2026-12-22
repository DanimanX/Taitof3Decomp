/* ROM 0x02FFBE: AI range-retreat check via Kk_02AC2E, then signed PRNG sign check to exit to 0x02FDDE. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02FFBE(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02FFC4u: goto L_02FFC4;
    case 0x02FFE0u: goto L_02FFE0;
    default: break;
    }
    CALL(Kk_02AC2E, 0x02AC2Eu, 0x02FFC4u);                           /* 0x02FFBE jsr $2ac2e.l */
L_02FFC4:
    if (r->d[0] == 0u) { r->pc = 0x02FDDEu; return 0; }              /* 0x02FFC4 beq.w $2fdde */
    CALL(Kk_001FFA, 0x001FFAu, 0x02FFCCu);                           /* 0x02FFC8 jsr $1ffa.w */
    if ((int16_t)r->d[0] < 0) { r->pc = 0x02FDDEu; return 0; }       /* 0x02FFCC bmi.w $2fdde */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));           /* 0x02FFD0 andi.w #$7, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x02FFD4 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x02FFE4u + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x02FFD6 move.w $2ffe4(pc, d0.w), d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02FFE0u);                           /* 0x02FFDA jsr $2a96a.l */
L_02FFE0:
    r->pc = 0x02FDDEu; return 0;                                     /* 0x02FFE0 bra.w $2fdde */
}
