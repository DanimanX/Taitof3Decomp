/* ROM 0x0C3EDC: tick the ending animation and deactivate the effect when it finishes. */
#include "bb_auto.h"

int Bb_0C3EDC(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[6] + 0x1u, rd8(m, r->a[6] + 0x1u) | 0x80u); /* 0x0C3EDC */
    if ((rd8(m, r->a[6] + 0x2u) & 0x80u) == 0u) /* 0x0C3EE2-0x0C3EE8 */
        goto animate;
    wr8(m, r->a[6], rd8(m, r->a[6]) & ~ 0x80u); /* 0x0C3EEA */
    r->a[7] += 4u; /* 0x0C3EEE */
    return 0;

animate:
    push_long(m, r, r->a[6]); /* 0x0C3EF0 */
    push_long(m, r, 0x0C3EF8u); /* 0x0C3EF2 */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 0x4u; /* 0x0C3EF8 */
    r->a[7] += 4u; /* 0x0C3EFC */
    return 0;
}
