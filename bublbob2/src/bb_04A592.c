/* ROM 0x04A592: subtract 0x8000 from long A5-0x7D7C (0x400284). */
#include "bb_auto.h"

int Bb_04A592(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t v = rd32(m, a5 - 0x7D7Cu) + 0xFFFF8000u; /* 0x04A592 addi.l #$ffff8000,-$7d7c(a5) */

    wr32(m, a5 - 0x7D7Cu, v);
    r->a[7] += 4u;                             /* 0x04A59A rts */
    return 0;
}
