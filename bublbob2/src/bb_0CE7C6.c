/* ROM 0x0CE7C6: set the boss phase flag, start its timer, and advance the substep. */
#include "bb_auto.h"

int Bb_0CE7C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t flags = r->a[5] + 0x6F00u;
    uint32_t a6 = r->a[6];

    wr8(m, flags, (uint8_t)(rd8(m, flags) | 1u));      /* 0x0CE7C6 bset */
    wr16(m, a6 + 0x64u, 0x78u);                       /* 0x0CE7CC move.w */
    wr8(m, a6 + 0x74u, (uint8_t)(rd8(m, a6 + 0x74u) + 1u)); /* 0x0CE7D2 addq.b */
    r->a[7] += 4u;                                     /* 0x0CE7D6 rts */
    return 0;
}
