/* ROM 0x0C75EA: animate the effect and signal its parent when the ending animation completes. */
#include "bb_auto.h"

int Bb_0C75EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t effect = r->a[6], sp = r->a[7];

    push_movem(m, r, 0x0300u); /* 0x0C75EA */
    uint32_t parent = rd32(m, effect + 0x30u); /* 0x0C75EE */
    r->a[0] = parent;
    if (rd8(m, effect + 2u) & 0x80u) { /* 0x0C75F2–0x0C75F8 */
        wr8(m, parent + 2u, rd8(m, parent + 2u) | 0x20u); /* 0x0C75FA */
        wr32(m, effect, 0u); /* 0x0C7600 */
    }
    push_long(m, r, effect); /* 0x0C7602 */
    push_long(m, r, 0x0C760Au); /* 0x0C7604 */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u; /* 0x0C760A */
    r->a[0] = rd32(m, sp - 8u); /* 0x0C760E */
    r->a[1] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u; /* 0x0C7612 */
    return 0;
}
