/* ROM 0x02CBFA: */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02CBFA(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02CC10u: goto L_02CC10;
    default: break;
    }
L_02CBFA:
    if ((int32_t)r->d[6] >= 0) { r->pc = 0x02C068u; return 0; }      /* 0x02CBFA tst.l d6 ; 0x02CBFC bpl.w $2c068 */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02CC00 clr.w $58(a2) */
    CALL(Kk_02A770, 0x02A770u, 0x02CC0Au);                           /* 0x02CC04 jsr $2a770.l */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02CC10u);                           /* 0x02CC0A jsr $2a8a2.l */
L_02CC10:
    goto L_02CBFA;                                                   /* 0x02CC10 bra.b $2cbfa */
}
