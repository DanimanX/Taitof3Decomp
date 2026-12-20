/* ROM 0x04EB8A: invert walker direction flag (A2+0x0A), reset step timer (A2+0), arm handler 0x04EB98, and fall through into Kk_04EB98. */
#include "kk_auto.h"

int Kk_04EB8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr8(m, a2 + 0x0Au, (uint8_t)~rd8(m, a2 + 0x0Au));              /* 0x04EB8A not.b $a(a2) */
    wr16(m, a2, 0u);                                               /* 0x04EB8E clr.w (a2) */
    wr32(m, a2 - 0x0Cu, 0x0004EB98u);                              /* 0x04EB90 move.l #$4eb98, -$c(a2) */
    return Kk_04EB98(m, r);                                        /* fall through to 0x04EB98 */
}
