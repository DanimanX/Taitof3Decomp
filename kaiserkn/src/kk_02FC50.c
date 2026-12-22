/* ROM 0x02FC50: task segment; set D0.w = 0x1A and call Kk_02A96A (stores D0.w to A2+0x58, sets D1 = 7, and yields 1 frame via 0x02A8A2 -> jsr $A86). */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02FC50(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02FC5Au: goto L_02FC5A;
    default: break;
    }
    r->d[0] = set_word(r->d[0], 0x1Au);                              /* 0x02FC50 move.w #$1a, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02FC5Au);                           /* 0x02FC54 jsr $2a96a.l */
L_02FC5A:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02FC5A bra.w $2e88c */
}
