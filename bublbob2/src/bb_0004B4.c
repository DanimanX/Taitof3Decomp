/* ROM 0x0004B4: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0004B4: shared epilogue: drop 48 bytes of stack arguments and return.
 * Fix (full-register check): SP must stop at the abort point (the rts itself),
 * so the entry's 4-byte return-address pop is not modelled. */
#include "bb_auto.h"

int Bb_0004B4(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 48u;   /* 0x0004B4 adda.w #$30,a7 */
    /* 0x0004B8 rts: the capture is aborted AT this rts (post PC 0x000004B8), so
     * its post SP is the one before the pop; do not add the rts' 4 here. */
    return 0;
}
