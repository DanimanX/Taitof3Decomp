/* ROM 0x0A907E: script-engine action (op0x0 jump target, A4 = the script
 * object) that sets the object's X velocity field at +0x64 to 0x00020000
 * (2.0 in 16.16) -- the "move right at speed 2" vector the movement code
 * 0x4A3E/0xA8936 adds to the X position at +0x46.
 *
 *   0A907E  move.l #$20000,$64(a4)
 *   0A9086  rts
 *
 * No branch, no callee: the only effect is that long word in the object. */
#include "ea_auto.h"

int Ea_0A907E(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 0x64u, 0x00020000u);         /* 0x0A907E */
    r->a[7] += 4u;                                 /* 0x0A9086 rts */
    return 0;
}
