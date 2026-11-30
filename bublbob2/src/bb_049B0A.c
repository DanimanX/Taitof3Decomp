/* ROM 0x049B0A: add 0x8000 (half a unit in 16.16) to the long at A5-0x7D7C. */
#include "bb_auto.h"

int Bb_049B0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t p = r->a[5] - 0x7D7Cu;

    wr32(m, p, rd32(m, p) + 0x8000u);           /* 0x049B0A addi.l #$8000,-$7d7c(a5) */
    r->a[7] += 4u;                              /* 0x049B12 rts */
    return 0;
}
