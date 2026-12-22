/* ROM 0x02E088: AI wait/hitstun loop; jumps to 0x02D4D8 if D6 >= 0 (signed), else clears A2+0x58, calls Kk_02A770, and yields 1 frame via 0x02A8A2 (jsr $A86). */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02E088(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02E09Eu: goto L_02E09E;
    default: break;
    }
L_02E088:
    if ((int32_t)r->d[6] >= 0) { r->pc = 0x02D4D8u; return 0; }      /* 0x02E088 tst.l d6 ; 0x02E08A bpl.w $2d4d8 */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02E08E clr.w $58(a2) */
    CALL(Kk_02A770, 0x02A770u, 0x02E098u);                           /* 0x02E092 jsr $2a770.l */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02E09Eu);                           /* 0x02E098 jsr $2a8a2.l */
L_02E09E:
    goto L_02E088;                                                   /* 0x02E09E bra.b $2e088 */
}
