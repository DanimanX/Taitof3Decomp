/* ROM 0x0C89DC: Advance the effect attributes and retire the effect on wraparound. */
#include "bb_auto.h"

int Bb_0C89DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t effect = r->a[6];

    wr8(m, effect + 0x11u, rd8(m, effect + 0x11u) + 8u); /* 0x0C89DC */
    wr8(m, effect + 0x10u, rd8(m, effect + 0x10u) + 8u); /* 0x0C89E0 */
    if (rd16(m, effect + 0x10u) == 0u) { /* 0x0C89E4–0x0C89E8 */
        wr32(m, effect, 0u); /* 0x0C89EA */
        goto out; /* 0x0C89EC */
    }
    r->a[0] = rd32(m, effect + 0x30u); /* 0x0C89EE */
    wr16(m, effect + 6u, rd16(m, r->a[0] + 6u)); /* 0x0C89F2 */
    wr16(m, effect + 0xAu, rd16(m, r->a[0] + 0xAu)); /* 0x0C89F8 */
    wr16(m, effect + 0xAu, rd16(m, effect + 0xAu) - 0xFFD8u); /* 0x0C89FE */
    push_long(m, r, effect); /* 0x0C8A04 */
    push_long(m, r, 0x0C8A0Cu); /* 0x0C8A06 */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u; /* 0x0C8A0C */
out:
    r->a[7] += 4u; /* 0x0C8A10 */
    return 0;
}
