/* ROM 0x00D294: clear the enable bit on the round display object. */
#include "bb_auto.h"

int Bb_00D294(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x7138u;
    uint8_t flags = rd8(m, addr);          /* 0x00D294 bclr.b #2,-$7138(a5) */

    wr8(m, addr, (uint8_t)(flags & ~4u));
    r->sr = (uint16_t)((r->sr & ~4u) | ((flags & 4u) == 0u ? 4u : 0u));
    r->a[7] += 4u;                       /* 0x00D29A rts */
    return 0;
}
