/* ROM 0x00C798: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x00C798: shared epilogue: drop 2 bytes of stack arguments and return
 * Fixed: SP - the capture stops at the 0x00C79A rts, so no +4 for the return address. */
#include "bb_auto.h"

int Bb_00C798(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 2u;   /* 0x00C798 addq.l #2,a7 */
    /* 0x00C79A: capture stops at the rts (no return-address pop) */
    return 0;
}
