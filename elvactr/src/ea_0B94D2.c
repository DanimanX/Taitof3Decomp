/* ROM 0x0B94D2: release the effect object at A2. Clear its handler long at
 * (A2) so the 0x0B941C slot walker (16 slots of 0x20 bytes at A5-0xA6A) stops
 * calling it, then push A2 onto the free-slot stack whose top pointer lives at
 * A5-0xA6E (0x407592): the stack grows down by one long per release and the
 * allocator at 0x0B948A pops it back up. Called by the two object steps at
 * 0x0B95A2 / 0x0B961A when they finish (A2 = their own slot). */
#include "ea_auto.h"

int Ea_0B94D2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t a2 = r->a[2];

    wr32(m, a2, 0u);                                /* 0x0B94D2 clr.l (a2) */

    r->a[0] = rd32(m, a5 - 0x0A6Eu);                /* 0x0B94D4 movea.l -$a6e(a5),a0 */
    r->a[0] -= 4u;                                  /* 0x0B94D8 move.l a2,-(a0) */
    wr32(m, r->a[0], a2);
    wr32(m, a5 - 0x0A6Eu, r->a[0]);                 /* 0x0B94DA move.l a0,-$a6e(a5) */

    r->a[7] += 4u;                                  /* 0x0B94DE rts */
    return 0;
}
