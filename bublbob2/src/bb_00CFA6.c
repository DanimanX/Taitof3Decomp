/* ROM 0x00CFA6: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x00CFA6: shared epilogue: drop 16 bytes of stack arguments and return.
 * Fix: the capture stops at the 0x00CFAA rts, so SP ends at entry+16, not +20. */
#include "bb_auto.h"

int Bb_00CFA6(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 16u;   /* 0x00CFA6 adda.w #$10,a7 */
    /* 0x00CFAA rts: capture exit PC, SP unchanged */
    return 0;
}
