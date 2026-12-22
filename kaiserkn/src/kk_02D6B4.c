/* ROM 0x02D6B4: AI task segment: call Kk_02A770 and Kk_001FFA until (D0.w & 3) != 0,
 * shift D0.w left by 3, then enter 0x02AB16 (sets A2+0x58=3, D1.w=D0.w) which yields 1 frame
 * at 0x000A86 via 0x02A8A2. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02D6B4(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02D6CCu: goto L_02D6CC;
    case 0x02D6ECu: goto L_02D6EC;
    default: break;
    }
L_02D6B4:
    CALL(Kk_02A770, 0x02A770u, 0x02D6BAu);                           /* 0x02D6B4 jsr $2a770.l */
    CALL(Kk_001FFA, 0x001FFAu, 0x02D6BEu);                           /* 0x02D6BA jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02D6BE andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_02D6B4;                      /* 0x02D6C2 beq.b $2d6b4 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] << 3));           /* 0x02D6C4 lsl.w #$3, d0 */
    CALL(Kk_02AB16, 0x02AB16u, 0x02D6CCu);                           /* 0x02D6C6 jsr $2ab16.l */
L_02D6CC:
    CALL(Kk_02AE04, 0x02AE04u, 0x02D6D2u);                           /* 0x02D6CC jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) { r->pc = 0x02D4D8u; return 0; }    /* 0x02D6D2 beq.w $2d4d8 */
    CALL(Kk_001FFA, 0x001FFAu, 0x02D6DAu);                           /* 0x02D6D6 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02D6DA andi.w #$3, d0 */
    if ((uint16_t)r->d[0] != 0u) { r->pc = 0x02D4D8u; return 0; }    /* 0x02D6DE bne.w $2d4d8 */
    r->d[0] = set_word(r->d[0], 0x32u);                              /* 0x02D6E2 move.w #$32, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02D6ECu);                           /* 0x02D6E6 jsr $2a96a.l */
L_02D6EC:
    r->pc = 0x02D4D8u; return 0;                                     /* 0x02D6EC bra.w $2d4d8 */
}
