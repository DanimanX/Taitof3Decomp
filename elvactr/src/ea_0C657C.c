/* ROM 0x0C657C: record one shadow copy of an object's 16-bit cell fields --
 * the word at A4+0x1C into A5+0x1CA6 and the word at A4+0x1E into A5-0x7EF6
 * (0x40010A with A5 = 0x408000).
 *
 *   0C657C  move.w $1c(a4), $1ca6(a5)
 *   0C6582  move.w $1e(a4), -$7ef6(a5)
 *   0C6588  rts
 *
 * Reached as slot 3 of the 4-entry D7*14 jump table at 0C6552, whose slots
 * 0/1/2/3 store the A4+0x1C/0x1E pair into A5+0x1CA0/0x1CA2/0x1CA4/0x1CA6
 * (and the matching A5-0x7F12..-0x7EF6 shadow); 0C6516 later re-copies the
 * selected A5+0x1CAx word down to A5-0x7F12/-0x7F0A/-0x7F02/-0x7EFA once the
 * per-slot flag words A5+0xA60/0xA24/0x9E8/0x9AC come up. No register changes;
 * only those two words are written. */
#include "ea_auto.h"

int Ea_0C657C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    wr16(m, a5 + 0x1CA6u, rd16(m, a4 + 0x001Cu));   /* 0x0C657C */
    wr16(m, a5 - 0x7EF6u, rd16(m, a4 + 0x001Eu));   /* 0x0C6582 */

    r->a[7] += 4u;                                  /* 0x0C6588 rts pops the PC */
    return 0;
}
