/* ROM 0x0C8D08: Move the projectile and start its next animation when the countdown ends. */
#include "bb_auto.h"

/* ROM 0x0C8CF8: Decrement both countdown bytes while either is nonzero. */
static void tick_countdown(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[6] + 0x10u) != 0u) { /* 0x0C8CF8–0x0C8CFC */
        wr8(m, r->a[6] + 0x10u, rd8(m, r->a[6] + 0x10u) - 1u); /* 0x0C8CFE */
        wr8(m, r->a[6] + 0x11u, rd8(m, r->a[6] + 0x11u) - 1u); /* 0x0C8D02 */
    }
    r->a[7] += 4u; /* 0x0C8D06 */
}

int Bb_0C8D08(const f3mem_t *m, f3regs_t *r)
{
    uint32_t effect = r->a[6];

    wr8(m, effect + 3u, rd8(m, effect + 3u) | 0x40u); /* 0x0C8D08 */
    wr8(m, effect + 2u, rd8(m, effect + 2u) | 0x40u); /* 0x0C8D0E */
    push_long(m, r, 0x0C8D16u); /* 0x0C8D14 */
    tick_countdown(m, r);
    push_long(m, r, 0x0C8D18u); /* 0x0C8D16 */
    tick_countdown(m, r);
    push_long(m, r, 0x0C8D1Au); /* 0x0C8D18 */
    tick_countdown(m, r);
    if (rd16(m, effect + 0x10u) == 0u) { /* 0x0C8D1A–0x0C8D1E */
        wr32(m, r->a[4], 0xC8D56u); /* 0x0C8D20 */
        wr32(m, effect + 0x38u, 0xC3888u); /* 0x0C8D26 */
        wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C8D2E */
        wr16(m, effect + 0x3Cu, 0u); /* 0x0C8D34 */
    }
    r->d[0] = rd32(m, effect + 0x2Cu); /* 0x0C8D38 */
    r->d[1] = rd32(m, effect + 0x28u); /* 0x0C8D3C */
    wr32(m, effect + 6u, rd32(m, effect + 6u) + r->d[0]); /* 0x0C8D40 */
    wr32(m, effect + 0xAu, rd32(m, effect + 0xAu) + r->d[1]); /* 0x0C8D44 */
    push_long(m, r, effect); /* 0x0C8D48 */
    push_long(m, r, 0x0C8D50u); /* 0x0C8D4A */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u; /* 0x0C8D50 */
    r->a[7] += 4u; /* 0x0C8D54 */
    return 0;
}
