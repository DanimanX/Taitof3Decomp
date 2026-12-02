/* ROM 0x0C7B3C: tick the stationary effect and notify its owner when it completes. */
#include "bb_auto.h"

static void animate(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, r->a[6]);
    push_long(m, r, ret);
    Bb_0431AE(m, r);
    r->a[7] += 4u;
}

int Bb_0C7B3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x0300u); /* 0x0C7B3C */
    uint32_t effect = r->a[6];

    uint32_t parent = r->a[0] = rd32(m, effect + 0x30u); /* 0x0C7B40 */
    wr8(m, effect + 0x1u, rd8(m, effect + 0x1u) | 0x80u); /* 0x0C7B44 */
    if (rd8(m, effect + 2u) & 0x80u) { /* 0x0C7B4A–0x0C7B50 */
        wr8(m, parent + 0x2u, rd8(m, parent + 0x2u) | 0x20u); /* 0x0C7B52 */
        wr32(m, effect, 0u); /* 0x0C7B58 */
    }
    animate(m, r, 0x0C7B62u); /* 0x0C7B5A–0x0C7B62 */
    /* 0x0C7B66 restore saved registers and return. */
    r->a[0] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;
    return 0;
}
