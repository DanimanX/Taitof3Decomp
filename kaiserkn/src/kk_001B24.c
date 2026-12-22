/* ROM 0x001B24: coin 2 jammed: like 0x001ABC with "COIN 2  ERROR"; stops at 0x001B50. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_001B24(const f3mem_t *m, f3regs_t *r)
{
    CALL(Kk_001AEE, 0x001AEEu, 0x001B28u);                           /* 0x001B24 jsr $1aee(pc) */
    r->a[7] -= 2u;                                                   /* 0x001B28 move.b #$2, -(a7) */
    wr8(m, r->a[7], 0x02u);
    CALL(Kk_09764A, 0x09764Au, 0x001B32u);                           /* 0x001B2C jsr $9764a.l */
    r->a[7] += 2u;                                                   /* 0x001B32 addq.l #$2, a7 */
    r->d[6] = set_word(r->d[6], 0x8300u);                            /* 0x001B34 move.w #$8300, d6 */
    r->a[0] = 0x61C836u;                                             /* 0x001B38 lea.l $61c836.l, a0 */
    push_long(m, r, 0x001B42u);                                      /* 0x001B3E jsr $22b2.w */
    r->pc = 0x0022B2u;
    return 0;
}
