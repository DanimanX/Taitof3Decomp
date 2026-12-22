/* ROM 0x02A596: wait, frame by frame through 0x02A8A2, until the byte A5+0x13A2 is set. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02A596(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02A59Au: goto L_02A59A;
    default: break;
    }
L_02A596:
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02A59Au);                           /* 0x02A596 jsr $2a8a2(pc) */
L_02A59A:
    if (rd8(m, r->a[5] + 0x13A2u) == 0u) goto L_02A596;              /* 0x02A59A tst.b $13a2(a5) ; 0x02A59E beq.b $2a596 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02A5A0 rts */
    r->a[7] += 4u;
    return 0;
}
