/* ROM 0x00D0B6: restore the registers saved by the background setup and return. */
#include "bb_auto.h"

int Bb_00D0B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    /* 0x00D0B6 movem.l (a7)+,d0-d7/a0-a4/a6 */
    for (unsigned i = 0; i < 8u; ++i, sp += 4u)
        r->d[i] = rd32(m, sp);
    for (unsigned i = 0; i < 5u; ++i, sp += 4u)
        r->a[i] = rd32(m, sp);
    r->a[6] = rd32(m, sp);
    r->a[7] = sp + 4u;
    r->a[7] += 4u; /* 0x00D0BA rts */
    return 0;
}
