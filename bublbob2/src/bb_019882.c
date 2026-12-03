/* ROM 0x019882: discard the palette-call arguments and restore D0 and D1. */
#include "bb_auto.h"

int Bb_019882(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] + 0x10u;            /* 0x019882 adda.w */

    r->d[0] = rd32(m, sp);                    /* 0x019886 movem.l */
    r->d[1] = rd32(m, sp + 4u);
    r->pc = rd32(m, sp + 8u) & 0xFFFFFFu;    /* 0x01988A rts */
    r->a[7] = sp + 12u;
    return 0;
}
