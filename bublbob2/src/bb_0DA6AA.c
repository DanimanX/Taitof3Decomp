/* ROM 0x0DA6AA: activate movement state 3 after thirty turns. */
#include "bb_auto.h"

int Bb_0DA6AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    if (rd8(m, obj + 0x66u) == 0u && rd8(m, obj + 0x6Cu) == 0x1Eu) { /* 0x0DA6AA-0x0DA6B6 */
        wr8(m, obj + 0x6Cu, 0u);               /* 0x0DA6B8 */
        wr8(m, obj + 0x66u, 3u);               /* 0x0DA6BC */
    }
    r->a[7] += 4u;                             /* 0x0DA6C2 */
    return 0;
}
