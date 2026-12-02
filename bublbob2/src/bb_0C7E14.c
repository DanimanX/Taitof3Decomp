/* ROM 0x0C7E14: tick the ending animation, remove the effect and notify its parent on completion. */
#include "bb_auto.h"

static void animate(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, r->a[6]);
    push_long(m, r, ret);
    Bb_0431AE(m, r);
    r->a[7] += 4u;
}

int Bb_0C7E14(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x0101u); /* 0x0C7E14 */
    uint32_t effect = r->a[6];

    uint32_t parent = r->a[0] = rd32(m, effect + 0x30u); /* 0x0C7E18 */
    if (rd8(m, effect + 2u) & 0x80u) { /* 0x0C7E1C–0x0C7E22 */
        wr32(m, effect, 0u); /* 0x0C7E24 */
        wr8(m, parent + 0x2u, rd8(m, parent + 0x2u) | 0x20u); /* 0x0C7E26–0x0C7E2C */
    } else {
        animate(m, r, 0x0C7E36u); /* 0x0C7E2E–0x0C7E36 */
        if (!rd16(m, parent + 0x3Eu)) /* 0x0C7E3A–0x0C7E42 */
            wr32(m, effect, 0u);
    }
    /* 0x0C7E44 restore saved registers and return. */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;
    return 0;
}
