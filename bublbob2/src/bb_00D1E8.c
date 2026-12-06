/* ROM 0x00D1E8: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x00D1E8: shared epilogue: drop 8 bytes of stack arguments and return.
 * Fixed (full-register check): the capture's post state is taken at the rts
 * 0x00D1EA, so the return-address pop is NOT part of the pair. */
#include "bb_auto.h"

int Bb_00D1E8(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 8u;   /* 0x00D1E8 addq.l #8,a7 */
    /* 0x00D1EA rts: the capture's post state is taken at the rts itself. */
    return 0;
}
