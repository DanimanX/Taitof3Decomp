/* ROM 0x02AFBC: roll non-zero 2-bit PRNG via 0x001FFA, test range >= 0xE0 via Kk_02AC20, and exit to 0x02AE64. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02AFBC(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02AFD4u: goto L_02AFD4;
    case 0x02AFE8u: goto L_02AFE8;
    default: break;
    }
L_02AFBC:
    CALL(Kk_001FFA, 0x001FFAu, 0x02AFC0u);                           /* 0x02AFBC jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02AFC0 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_02AFBC;                      /* 0x02AFC4 beq.b $2afbc */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] << 3));           /* 0x02AFC6 lsl.w #$3, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02AFC8 swap d0 */
    r->d[0] = set_word(r->d[0], 0xE0u);                              /* 0x02AFCA move.w #$e0, d0 */
    CALL(Kk_02AC20, 0x02AC20u, 0x02AFD4u);                           /* 0x02AFCE jsr $2ac20.l */
L_02AFD4:
    if (r->d[0] != 0u) { r->pc = 0x02AE64u; return 0; }              /* 0x02AFD4 bne.w $2ae64 */
    CALL(Kk_001FFA, 0x001FFAu, 0x02AFDCu);                           /* 0x02AFD8 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02AFDC andi.w #$3, d0 */
    if ((uint16_t)r->d[0] != 0u) { r->pc = 0x02AE64u; return 0; }    /* 0x02AFE0 bne.w $2ae64 */
    CALL(Kk_02B174, 0x02B174u, 0x02AFE8u);                           /* 0x02AFE4 jsr $2b174(pc) */
L_02AFE8:
    r->pc = 0x02AE64u; return 0;                                     /* 0x02AFE8 bra.w $2ae64 */
}
