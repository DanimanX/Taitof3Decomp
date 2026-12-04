/* ROM 0x0DACC0: after 30 turns in state zero, clear the turn counter
 * and enter state three. */
#include "bb_auto.h"

int Bb_0DACC0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];

    if (rd8(m, obj + 0x64u) == 0u && /* 0x0DACC0-0x0DACC4 */
        rd8(m, obj + 0x6Au) == 0x1Eu) { /* 0x0DACC6-0x0DACCC */
        wr8(m, obj + 0x6Au, 0u); /* 0x0DACCE */
        wr8(m, obj + 0x64u, 3u); /* 0x0DACD2 */
    }
    r->a[7] += 4u; /* 0x0DACD8 */
    return 0;
}
