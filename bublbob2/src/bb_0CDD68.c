/* ROM 0x0CDD68: trigger state +0x66 = 3 and clear +0x6C when +0x66 is 0 and +0x6C reaches 0x1E. */
#include "bb_auto.h"

int Bb_0CDD68(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x66u) == 0u && rd8(m, a6 + 0x6Cu) == 0x1Eu) { /* 0x0CDD68-0x0CDD74 */
        wr8(m, a6 + 0x6Cu, 0u);                /* 0x0CDD76 */
        wr8(m, a6 + 0x66u, 3u);                /* 0x0CDD7A */
    }
    r->a[7] += 4u;                             /* 0x0CDD80 rts */
    return 0;
}
