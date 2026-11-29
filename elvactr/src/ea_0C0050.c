/* ROM 0x0C0050: always-true script condition stub — it reads the long at (A6)
 * into D5 (the dispatcher's "next handler" pointer) and returns -1 in D0.
 *
 *   0C0050  move.l (A6),D5
 *   0C0052  moveq  #-1,D0
 *   0C0054  rts
 *
 * It is a sibling of the 0xC0056/0xC0060/... predicate stubs and has no static
 * caller in the ROM (it is reachable only through a dispatcher that never runs
 * in attract/play), so the capture is a synthetic injection.
 * Only D0 (full long = 0xFFFFFFFF, moveq sign-extends) and D5 change; A6 and
 * memory are untouched, and the rts pops the return address. */
#include "ea_auto.h"

int Ea_0C0050(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0C0050 move.l (A6),D5 */
    r->d[5] = rd32(m, r->a[6]);

    /* 0x0C0052 moveq #-1,D0 */
    r->d[0] = 0xFFFFFFFFu;

    /* 0x0C0054 rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
