/* ROM 0x02ECD0: AI wait-and-approach loop; calls 0x02A8A2 (yielding 1 frame at 0x000A86), then branches to 0x02E88C or loops/triggers action 0x15 via 0x02A9E0. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02ECD0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02ECD6u: goto L_02ECD6;
    case 0x02ECF8u: goto L_02ECF8;
    default: break;
    }
L_02ECD0:
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02ECD6u);                           /* 0x02ECD0 jsr $2a8a2.l */
L_02ECD6:
    if ((int32_t)r->d[7] >= 0) { r->pc = 0x02E88Cu; return 0; }      /* 0x02ECD6 tst.l d7 ; 0x02ECD8 bpl.w $2e88c */
    if ((uint16_t)r->d[2] > 0x48u) goto L_02ECD0;                    /* 0x02ECDC cmpi.w #$48, d2 ; 0x02ECE0 bhi.b $2ecd0 */
    if ((int16_t)r->d[3] < -0x30) goto L_02ECD0;                     /* 0x02ECE2 cmpi.w #$ffd0, d3 ; 0x02ECE6 blt.b $2ecd0 */
    if ((int16_t)r->d[3] > 0x10) goto L_02ECD0;                      /* 0x02ECE8 cmpi.w #$10, d3 ; 0x02ECEC bgt.b $2ecd0 */
    r->d[0] = set_word(r->d[0], 0x15u);                              /* 0x02ECEE move.w #$15, d0 */
    CALL(Kk_02A9E0, 0x02A9E0u, 0x02ECF8u);                           /* 0x02ECF2 jsr $2a9e0.l */
L_02ECF8:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02ECF8 bra.w $2e88c */
}
