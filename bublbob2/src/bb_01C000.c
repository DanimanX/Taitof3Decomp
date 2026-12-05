/* ROM 0x01C000: drift case of the airborne enemy physics 0x01BEFA (entered
 * from the 16-entry jump table at 0x01BFC2, index 12 and 15): the velocity
 * d0 is AND-filled with the low byte of d2 (the "slow" variant) and
 * subtracted from the object's x (+6). It then branches to the shared tail
 * 0x01C032 of 0x01BEAC, so this fragment owns 0x01C000-0x01C006 only.
 * Capture: injected call, exit PC 0x01C032 (the bra target), so a7 is left as
 * at entry - the epilogue and rts belong to 0x01BEAC and are not part of it. */
#include "bb_auto.h"

int Bb_01C000(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], d0 = r->d[0];

    r->d[0] = d0 = (d0 & 0xFFFFFF00u) | ((d0 & 0xFFu) & (r->d[2] & 0xFFu)); /* 0x01C000 and.b d2,d0 */
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) - d0);   /* 0x01C002 sub.l d0,$6(a6) */
    /* 0x01C006 bra.b 0x01C032 - the shared tail of 0x01BEAC (capture exit) */
    return 0;
}
