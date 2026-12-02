/* ROM 0x0C8D56: Continue projectile motion until the animation completion flag is set. */
#include "bb_auto.h"

int Bb_0C8D56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t effect = r->a[6];

    if ((rd8(m, effect + 2u) & 0x80u) != 0u) { /* 0x0C8D56–0x0C8D5C */
        wr32(m, effect, 0u); /* 0x0C8D5E */
        goto out; /* 0x0C8D60 */
    }
    r->d[0] = rd32(m, effect + 0x2Cu); /* 0x0C8D62 */
    r->d[1] = rd32(m, effect + 0x28u); /* 0x0C8D66 */
    wr32(m, effect + 6u, rd32(m, effect + 6u) + r->d[0]); /* 0x0C8D6A */
    wr32(m, effect + 0xAu, rd32(m, effect + 0xAu) + r->d[1]); /* 0x0C8D6E */
    push_long(m, r, effect); /* 0x0C8D72 */
    push_long(m, r, 0x0C8D7Au); /* 0x0C8D74 */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u; /* 0x0C8D7A */
out:
    r->a[7] += 4u; /* 0x0C8D7E */
    return 0;
}
