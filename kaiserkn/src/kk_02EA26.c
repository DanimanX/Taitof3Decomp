/* ROM 0x02EA26: call Kk_02A770 and draw RNG via Kk_001FFA until (D0 & 3) != 0, shift left 3, then call Kk_02AB1E (yields at 0x000A86 via 0x02A8A2). */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02EA26(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02EA3Eu: goto L_02EA3E;
    default: break;
    }
L_02EA26:
    CALL(Kk_02A770, 0x02A770u, 0x02EA2Cu);                           /* 0x02EA26 jsr $2a770.l */
    CALL(Kk_001FFA, 0x001FFAu, 0x02EA30u);                           /* 0x02EA2C jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02EA30 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_02EA26;                      /* 0x02EA34 beq.b $2ea26 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] << 3));           /* 0x02EA36 lsl.w #$3, d0 */
    CALL(Kk_02AB1E, 0x02AB1Eu, 0x02EA3Eu);                           /* 0x02EA38 jsr $2ab1e.l */
L_02EA3E:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02EA3E bra.w $2e88c */
}
