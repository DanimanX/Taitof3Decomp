/* ROM 0x0D1D50: clear bit 2 of the flag byte at A5-0x7138. */
#include "bb_auto.h"

int Bb_0D1D50(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t flags = r->a[5] - 0x7138u;

    wr8(m, flags, (uint8_t)(rd8(m, flags) & ~0x04u));   /* 0x0D1D50 */
    r->a[7] += 4u;                                     /* 0x0D1D56 rts */
    return 0;
}
