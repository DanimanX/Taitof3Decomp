/* ROM 0x0C2756: when sub-state +0x66 is 0 and timer +0x6C reaches 0x1E, reset +0x6C and enter sub-state 3. */
#include "bb_auto.h"

int Bb_0C2756(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x66u) == 0u && rd8(m, a6 + 0x6Cu) == 0x1Eu) { /* 0x0C2756-0x0C2762 */
        wr8(m, a6 + 0x6Cu, 0u);                /* 0x0C2764 */
        wr8(m, a6 + 0x66u, 3u);                /* 0x0C2768 */
    }
    r->a[7] += 4u;                             /* 0x0C276E rts */
    return 0;
}
