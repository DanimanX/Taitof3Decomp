/* ROM 0x01074A: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x01074A: a bare `rts` (2 bytes, the whole function). The only caller is
 * `bsr.w 0x1074A` at 0x106F8, in the boot/debug block that follows the
 * "WAIT A MOMENT" string (0x106E8) and then spins on bit 4 of A5-0x7854 while
 * copying ten longs from A5-0x7F12.. to A5-0x7EEA... That call site is itself
 * never reached from game code, and 0x1074A does nothing beyond returning:
 *
 *   01074A  4E75          rts
 *
 * No register is read or written and no memory is touched; the rts only pops
 * the return address, i.e. A7 = entry SP + 4. */
#include "ea_auto.h"

int Ea_01074A(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                 /* 0x01074A rts */
    return 0;
}
