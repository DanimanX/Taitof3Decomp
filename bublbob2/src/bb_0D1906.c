/* ROM 0x0D1906: initialise the boss HP indicator (called from the A5+0x6F18
 * dispatch of 0x0D18EE): clear the timers A5+0x6F19 / A5+0x6F15 and advance
 * the phase counter A5+0x6F18. */
#include "bb_auto.h"

int Bb_0D1906(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr8(m, a5 + 0x6F19u, 0u);                              /* 0x0D1906 clr.b $6f19(a5) */
    wr8(m, a5 + 0x6F15u, 0u);                              /* 0x0D190A clr.b $6f15(a5) */
    wr8(m, a5 + 0x6F18u, (uint8_t)(rd8(m, a5 + 0x6F18u) + 1u)); /* 0x0D190E addq.b #1,$6f18(a5) */
    r->a[7] += 4u;                                         /* 0x0D1912 rts */
    return 0;
}
