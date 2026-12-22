/* ROM 0x02D664: AI attack decision handler; check |D2.w| >= 0xE0 via Kk_02AC20, aggressiveness via Kk_02AE04, and PRNG low 2 bits, exiting to 0x02D4D8. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02D664(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02D674u: goto L_02D674;
    case 0x02D692u: goto L_02D692;
    case 0x02D698u: goto L_02D698;
    case 0x02D6A4u: goto L_02D6A4;
    case 0x02D6B0u: goto L_02D6B0;
    default: break;
    }
    r->d[0] = set_word(r->d[0], 0x3Cu);                              /* 0x02D664 move.w #$3c, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02D668 swap d0 */
    r->d[0] = set_word(r->d[0], 0xE0u);                              /* 0x02D66A move.w #$e0, d0 */
    CALL(Kk_02AC20, 0x02AC20u, 0x02D674u);                           /* 0x02D66E jsr $2ac20.l */
L_02D674:
    if (r->d[0] == 0u) { r->pc = 0x02D4D8u; return 0; }              /* 0x02D674 beq.w $2d4d8 */
    CALL(Kk_02AE04, 0x02AE04u, 0x02D67Eu);                           /* 0x02D678 jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) { r->pc = 0x02D4D8u; return 0; }    /* 0x02D67E beq.w $2d4d8 */
    CALL(Kk_001FFA, 0x001FFAu, 0x02D686u);                           /* 0x02D682 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02D686 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) { r->pc = 0x02D4D8u; return 0; }    /* 0x02D68A beq.w $2d4d8 */
    CALL(Kk_02D832, 0x02D832u, 0x02D692u);                           /* 0x02D68E jsr $2d832(pc) */
L_02D692:
    CALL(Kk_02ACB4, 0x02ACB4u, 0x02D698u);                           /* 0x02D692 jsr $2acb4.l */
L_02D698:
    if ((uint16_t)r->d[0] <= 0xA0u) { r->pc = 0x02D4D8u; return 0; } /* 0x02D698 cmpi.w #$a0, d0 ; 0x02D69C bls.w $2d4d8 */
    CALL(Kk_001FFA, 0x001FFAu, 0x02D6A4u);                           /* 0x02D6A0 jsr $1ffa.w */
L_02D6A4:
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02D6A4 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] != 0u) { r->pc = 0x02D4D8u; return 0; }    /* 0x02D6A8 bne.w $2d4d8 */
    CALL(Kk_02D86C, 0x02D86Cu, 0x02D6B0u);                           /* 0x02D6AC jsr $2d86c(pc) */
L_02D6B0:
    r->pc = 0x02D4D8u; return 0;                                     /* 0x02D6B0 bra.w $2d4d8 */
}
