/* ROM 0x0095C2: tile viewer: start: clear the screen; code 0, colour 0xC4, width 16, then 0x0095EA. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_0095C2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x0095C8u: goto L_0095C8;          /* back from the sprite viewer */
    default: break;
    }
    CALL(Kk_00032E, 0x00032Eu, 0x0095C8u);                           /* 0x0095C2 jsr $32e.l */
L_0095C8:
    CALL(Kk_000D0C, 0x000D0Cu, 0x0095CCu);                           /* 0x0095C8 jsr $d0c.w */
    CALL(Kk_002640, 0x002640u, 0x0095D2u);                           /* 0x0095CC jsr $2640.l */
    CALL(Kk_0026BA, 0x0026BAu, 0x0095D8u);                           /* 0x0095D2 jsr $26ba.l */
    wr16(m, r->a[5] - 0x7EE4u, 0u);                                  /* 0x0095D8 clr.w -$7ee4(a5) */
    wr16(m, r->a[5] - 0x7EECu, 0u);                                  /* 0x0095DC clr.w -$7eec(a5) */
    r->d[0] = 0xC4000000u;                                           /* 0x0095E0 move.l #$c4000000, d0 */
    r->d[1] = set_word(r->d[1], 0x10u);                              /* 0x0095E6 move.w #$10, d1 */
    r->pc = 0x0095EAu; return Kk_0095EA(m, r);
}
