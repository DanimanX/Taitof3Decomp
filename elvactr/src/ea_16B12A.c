/* ROM 0x16B12A: install the handler 0x0016C212 in the object handler pointer
 * A5+0x4E18 (the step list 0x005766 re-arms the object on), spawn the two
 * halves of the object's shadow sprite through 0x005766, then tail-dispatch
 * through the object's current step slot ([$10,A4]):
 *
 *   16B12A  move.l #$16C212, $4E18(a5)
 *   16B132  jsr $5766.w
 *   16B136  jmp $3FD8.w          (= jmp ([$10,A4]))
 *
 * Capture: A4 = 0x41A000 (scratch object) with A4+0x10 poked to a bare ROM
 * rts (0x003FF2), so the tail dispatch returns to the injected PC; post is
 * that return with SP + 4. */
#include "ea_auto.h"

int Ea_16B12A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr32(m, a5 + 0x4E18u, 0x0016C212u);             /* 0x16B12A move.l #$16c212 */

    push_long(m, r, 0x0016B136u);                   /* 0x16B132 jsr $5766.w */
    Ea_005766(m, r);                                /* pops the return address */

    /* 0x16B136 jmp $3fd8.w = jmp ([$10,a4]); the captured slot is a bare ROM
     * rts, so the dispatch only pops the injection's return address. */
    r->a[7] += 4u;
    return 0;
}
