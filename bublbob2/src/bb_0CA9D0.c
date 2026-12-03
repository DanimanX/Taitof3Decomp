/* ROM 0x0CA9D0: step the angle byte in the direction selected by +0x67. */
#include "bb_auto.h"

int Bb_0CA9D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint8_t angle = rd8(m, enemy + 0x64u);
    if (rd8(m, enemy + 0x67u) == 0u)                 /* 0x0CA9D0-0x0CA9D4 */
        wr8(m, enemy + 0x64u, angle + 1u);          /* 0x0CA9D6-0x0CA9DA */
    else
        wr8(m, enemy + 0x64u, angle - 1u);          /* 0x0CA9DC */
    r->a[7] += 4u;                                 /* 0x0CA9E0 rts */
    return 0;
}
