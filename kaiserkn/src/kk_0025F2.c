/* ROM 0x0025F2: clear the 28 text lines of the screen. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_0025F2(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x61CED0u;                                             /* 0x0025F2 lea.l $61ced0.l, a0 */
    r->d[0] = set_word(r->d[0], 0x28u);                              /* 0x0025F8 move.w #$28, d0 */
    r->d[1] = set_word(r->d[1], 0x1Cu);                              /* 0x0025FC move.w #$1c, d1 */
    CALL(Kk_001FD2, 0x001FD2u, 0x002604u);                           /* 0x002600 jsr $1fd2(pc) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x002604 rts */
    r->a[7] += 4u;
    return 0;
}
