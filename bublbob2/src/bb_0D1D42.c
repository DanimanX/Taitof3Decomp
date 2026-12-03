/* ROM 0x0D1D42: initialize the two words at A5+0xF6 and A5+0xF8. */
#include "bb_auto.h"

int Bb_0D1D42(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[5] + 0xF6u, 0x11u);                  /* 0x0D1D42 */
    wr16(m, r->a[5] + 0xF8u, 1u);                     /* 0x0D1D48 */
    r->a[7] += 4u;                                     /* 0x0D1D4E rts */
    return 0;
}
