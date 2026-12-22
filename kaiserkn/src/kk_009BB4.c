/* ROM 0x009BB4: palette viewer of the test menu: write the title and clear the timer. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_009BB4(const f3mem_t *m, f3regs_t *r)
{
    CALL(Kk_009BBE, 0x009BBEu, 0x009BB8u);                           /* 0x009BB4 jsr $9bbe(pc) */
    wr32(m, r->a[5] - 0x7EACu, 0u);                                  /* 0x009BB8 clr.l -$7eac(a5) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x009BBC rts */
    r->a[7] += 4u;
    return 0;
}
