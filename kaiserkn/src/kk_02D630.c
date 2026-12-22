/* ROM 0x02D630: roll PRNG attack distance/delay in D0, check range via Kk_02AC20 (D0.w=0xE0) and aggressiveness via Kk_02AE04, exiting to 0x02D4D8. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02D630(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02D648u: goto L_02D648;
    case 0x02D662u: goto L_02D662;
    default: break;
    }
L_02D630:
    CALL(Kk_001FFA, 0x001FFAu, 0x02D634u);                           /* 0x02D630 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02D634 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_02D630;                      /* 0x02D638 beq.b $2d630 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] << 3));           /* 0x02D63A lsl.w #$3, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02D63C swap d0 */
    r->d[0] = set_word(r->d[0], 0xE0u);                              /* 0x02D63E move.w #$e0, d0 */
    CALL(Kk_02AC20, 0x02AC20u, 0x02D648u);                           /* 0x02D642 jsr $2ac20.l */
L_02D648:
    CALL(Kk_02AE04, 0x02AE04u, 0x02D64Eu);                           /* 0x02D648 jsr $2ae04.l */
    if ((uint16_t)r->d[0] != 0u) { r->pc = 0x02D4D8u; return 0; }    /* 0x02D64E bne.w $2d4d8 */
L_02D652:
    CALL(Kk_001FFA, 0x001FFAu, 0x02D656u);                           /* 0x02D652 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02D656 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) { r->pc = 0x02D4D8u; return 0; }    /* 0x02D65A beq.w $2d4d8 */
    CALL(Kk_02D86C, 0x02D86Cu, 0x02D662u);                           /* 0x02D65E jsr $2d86c(pc) */
L_02D662:
    goto L_02D652;                                                   /* 0x02D662 bra.b $2d652 */
}
