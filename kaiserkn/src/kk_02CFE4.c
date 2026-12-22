/* ROM 0x02CFE4: set action D0.w = 0x33 and call Kk_02A96A (writes A2+0x58, sets D1=7, yields 1 frame via 0x02A8A2 -> 0x000A86); trailing bra.w 0x02C068 is after the yield. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02CFE4(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02CFEEu: goto L_02CFEE;
    default: break;
    }
    r->d[0] = set_word(r->d[0], 0x33u);                              /* 0x02CFE4 move.w #$33, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02CFEEu);                           /* 0x02CFE8 jsr $2a96a.l */
L_02CFEE:
    r->pc = 0x02C068u; return 0;                                     /* 0x02CFEE bra.w $2c068 */
}
