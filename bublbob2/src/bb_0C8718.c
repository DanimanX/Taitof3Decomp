/* ROM 0x0C8718: Move the projectile until collision switches it to the impact state. */
#include "bb_auto.h"

int Bb_0C8718(const f3mem_t *m, f3regs_t *r)
{
    uint32_t effect = r->a[6];

    push_movem(m, r, 0x0100u); /* 0x0C8718 */
    wr16(m, effect + 0x16u, 6u); /* 0x0C871C */
    r->a[0] = rd32(m, r->a[5] + 0x6E92u); /* 0x0C8722 */
    if (rd8(m, effect + 1u) & 3u) { /* 0x0C8726–0x0C8734 */
        wr32(m, r->a[4], 0xC877Eu); /* 0x0C8736 */
        wr8(m, effect + 0x22u, 4u); /* 0x0C873C */
        wr32(m, effect + 0x38u, 0xC36D4u); /* 0x0C8742 */
        wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C874A */
        wr16(m, effect + 0x3Cu, 0u); /* 0x0C8750 */
        wr8(m, effect + 0xEu, 0xD4u); /* 0x0C8754 */
        push_long(m, r, effect); /* 0x0C875A */
        push_long(m, r, 0x0C8762u); /* 0x0C875C */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u; /* 0x0C8762 */
    } else { /* 0x0C8766 */
        r->d[0] = rd32(m, effect + 0x2Cu); /* 0x0C8768 */
        r->d[1] = rd32(m, effect + 0x28u); /* 0x0C876C */
        wr32(m, effect + 6u, rd32(m, effect + 6u) + r->d[0]); /* 0x0C8770 */
        wr32(m, effect + 0xAu, rd32(m, effect + 0xAu) + r->d[1]); /* 0x0C8774 */
    }
    r->a[0] = rd32(m, r->a[7]); /* 0x0C8778 */
    r->a[7] += 4u;
    r->a[7] += 4u; /* 0x0C877C */
    return 0;
}
