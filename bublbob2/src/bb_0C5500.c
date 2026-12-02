/* ROM 0x0C5500: tick the ending animation and clear exhausted effects. */
#include "bb_auto.h"

int Bb_0C5500(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[6] + 0x1u, rd8(m, r->a[6] + 0x1u) | 0x80u); /* 0x0C5500 */
    if ((rd8(m, r->a[6] + 0x2u) & 0x80u) == 0u) /* 0x0C5506-0x0C550C */
        goto animate;
    wr32(m, r->a[6], 0u); /* 0x0C550E */

animate:
    push_long(m, r, r->a[6]); /* 0x0C5510 */
    push_long(m, r, 0x0C5518u); /* 0x0C5512 */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 0x4u; /* 0x0C5518 */
    r->a[7] += 4u; /* 0x0C551C */
    return 0;
}
