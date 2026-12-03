/* ROM 0x0B191E: Advance the effect animation or release the expired effect. */
#include "bb_auto.h"

/* 0x0B189E: stop the effect sound and release its active bit and slot. */
static int release_effect(const f3mem_t *m, f3regs_t *r)
{
    uint32_t effect = r->a[6], active = r->a[5] + 0x6A62u;
    r->a[7] -= 2u;                               /* 0x0B189E */
    wr16(m, r->a[7], 0x71u);
    push_long(m, r, 0x0B18A8u);                   /* 0x0B18A2 */
    if (Bb_0F44B6(m, r) < 0)
        return -1;
    r->a[7] += 2u;                               /* 0x0B18A8 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, effect + 0x15u); /* 0x0B18AA */
    wr8(m, active, rd8(m, active) & ~(1u << (r->d[0] & 7u))); /* 0x0B18AE */
    wr8(m, effect + 0x26u, rd8(m, effect + 0x26u) | 4u); /* 0x0B18B2 */
    wr8(m, effect + 0x22u, 0u);                   /* 0x0B18B8 */
    wr32(m, effect, 0u);                         /* 0x0B18BC */
    r->a[7] += 4u;                               /* 0x0B18BE */
    return 0;
}

int Bb_0B191E(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, r->a[6] + 2u) & 0x80u)           /* 0x0B191E-0x0B1924 */
        return release_effect(m, r);           /* 0x0B189E */
    push_long(m, r, r->a[6]);                   /* 0x0B1928 */
    push_long(m, r, 0x0B1930u);                 /* 0x0B192A */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 8u;                              /* 0x0B1930-0x0B1934 */
    return 0;
}
