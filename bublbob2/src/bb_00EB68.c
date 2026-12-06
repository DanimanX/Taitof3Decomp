/* ROM 0x00EB68: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x00EB68: shared epilogue: drop 2 bytes of stack arguments and return.
 * Fix (full-register check): SP stops at the abort point (the rts itself), so
 * the return-address pop is not modelled. */
#include "bb_auto.h"

int Bb_00EB68(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 2u;   /* 0x00EB68 addq.l #2,a7 */
    /* 0x00EB6A rts: the capture is aborted AT this rts (post PC 0x0000EB6A), so
     * its post SP is the one before the pop; do not add the rts' 4 here. */
    return 0;
}
