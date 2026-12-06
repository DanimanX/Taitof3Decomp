/* ROM 0x0021F0: epilogue of the Line-A 0xA01F call site at 0x0021EC, not a
 * self-contained function: it drops the four argument longs that site pushed
 * (2+2+2+2 bytes plus 2 x pea.l = 0x10), advances A0 past the 0x40-byte table
 * entry it selected, and returns.
 *
 * Fixed (full-register check): the capture's post state is taken at the rts
 * 0x0021F8, so the return-address pop is NOT part of the pair. */
#include "bb_auto.h"

int Bb_0021F0(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 0x10u;       /* 0x0021F0 adda.w #$10,a7 */
    r->a[0] += 0x40u;       /* 0x0021F4 adda.w #$40,a0 */
    /* 0x0021F8 rts: the capture's post state is taken at the rts itself, so the
     * return-address pop is not part of the pair. */
    return 0;
}
