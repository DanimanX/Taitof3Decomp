/* ROM 0x0A80C2: increment enemy state +0x6C when both bit 7 of +0x65 and bit 7 of +0x02 are set. */
#include "bb_auto.h"

int Bb_0A80C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if ((rd8(m, a6 + 0x65u) & 0x80u) && (rd8(m, a6 + 0x02u) & 0x80u)) { /* 0x0A80C2-0x0A80D0 */
        wr8(m, a6 + 0x6Cu, (uint8_t)(rd8(m, a6 + 0x6Cu) + 1u));         /* 0x0A80D2 */
    }
    r->a[7] += 4u;                                                      /* 0x0A80D6 / 0x0A80D8 rts */
    return 0;
}
