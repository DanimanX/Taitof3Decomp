/* ROM 0x0C6308: mark the projectile for expiry and tick its animation. */
#include "bb_auto.h"

static void animate(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, r->a[6]);
    push_long(m, r, ret);
    Bb_0431AE(m, r);
    r->a[7] += 4u;
}

int Bb_0C6308(const f3mem_t *m, f3regs_t *r)
{

    uint32_t effect = r->a[6];
    wr8(m, effect + 0x1u, rd8(m, effect + 0x1u) | 0x80u); /* 0x0C6308 */
    if (rd8(m, effect + 2u) & 0x80u) /* 0x0C630E–0x0C6316 */
        wr32(m, effect, 0u);
    animate(m, r, 0x0C6320u); /* 0x0C6318–0x0C6320 */
    r->a[7] += 4u; /* 0x0C6324 */
    return 0;
}
