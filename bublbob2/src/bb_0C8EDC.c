/* ROM 0x0C8EDC: Advance the indicator or signal that it has reached its limit. */
#include "bb_auto.h"

int Bb_0C8EDC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t effect = r->a[6];

    push_movem(m, r, 0x0F07u); /* 0x0C8EDC */
    r->a[0] = 0x610108u; /* 0x0C8EE0 */
    wr8(m, effect + 0x26u, rd8(m, effect + 0x26u) - 1u); /* 0x0C8EE6 */
    if ((rd8(m, effect + 0x26u) & 0x80u) == 0u) /* 0x0C8EE6–0x0C8EEA */
        goto out;
    wr8(m, effect + 0x26u, 0u); /* 0x0C8EEC */
    r->d[0] = 0u; /* 0x0C8EF2 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[5] + 0x6F16u)); /* 0x0C8EF4 */
    if ((int8_t)r->d[0] <= (int8_t)rd8(m, effect + 0x25u)) { /* 0x0C8EF8–0x0C8EFC */
        wr8(m, r->a[5] + 0x6F17u, 1u); /* 0x0C8EFE */
        wr32(m, effect, 0u); /* 0x0C8F04 */
        goto out; /* 0x0C8F06 */
    }
    wr16(m, effect + 6u, rd16(m, effect + 6u) + 8u); /* 0x0C8F08 */
    wr8(m, effect + 0x25u, rd8(m, effect + 0x25u) + 1u); /* 0x0C8F0C */
out:
    r->d[0] = rd32(m, r->a[7]); /* 0x0C8F10 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 0xCu);
    r->a[1] = rd32(m, r->a[7] + 0x10u);
    r->a[2] = rd32(m, r->a[7] + 0x14u);
    r->a[3] = rd32(m, r->a[7] + 0x18u);
    r->a[7] += 0x1Cu;
    r->a[7] += 4u; /* 0x0C8F14 */
    return 0;
}
