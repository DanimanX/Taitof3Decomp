/* ROM 0x0C66A0: animate an expiring horizontal effect until its animation ends. */
#include "bb_auto.h"

static void animate(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, r->a[6]);
    push_long(m, r, ret);
    Bb_0431AE(m, r);
    r->a[7] += 4u;
}

int Bb_0C66A0(const f3mem_t *m, f3regs_t *r)
{

    uint32_t effect = r->a[6];
    wr8(m, effect + 0x1u, rd8(m, effect + 0x1u) | 0x80u); /* 0x0C66A0 */
    if (rd8(m, effect + 2u) & 0x80u) /* 0x0C66A6–0x0C66AC */
        wr32(m, effect, 0u); /* 0x0C66AE–0x0C66B0 */
    else
        animate(m, r, 0x0C66BAu); /* 0x0C66B2–0x0C66BA */
    r->a[7] += 4u; /* 0x0C66BE */
    return 0;
}
