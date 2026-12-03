/* ROM 0x0B183E: Drop the effect one tile or enter its supported state. */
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

int Bb_0B183E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t effect = r->a[6];
    uint16_t y = rd16(m, effect + 0xAu);
    if ((int16_t)y < 0xDC) {                     /* 0x0B183E-0x0B1844 */
        uint32_t col = rd16(m, effect + 6u) >> 3; /* 0x0B1848-0x0B184E */
        col = col < 2u ? 0u : col - 2u;          /* 0x0B1850-0x0B1854 */
        uint32_t row = y >> 3;                   /* 0x0B1856-0x0B185C */
        row = row < 2u ? 0u : row - 2u;          /* 0x0B185E-0x0B1862 */
        r->d[3] = (row * 0x24u & 0xFFFF0000u) |
                  (uint16_t)(row * 0x24u + col); /* 0x0B1864-0x0B1868 */
        uint32_t cell = r->a[5] - 0xAD8u + (int16_t)r->d[3]; /* 0x0B186A-0x0B186E */
        r->a[1] = cell;
        r->d[2] = rd8(m, cell);                 /* 0x0B1870-0x0B1876 */
        if (r->d[2]) {                          /* 0x0B1878 */
            r->a[1] = cell + 0x24u;             /* 0x0B187A */
            r->d[2] = rd8(m, r->a[1]);          /* 0x0B1880-0x0B1886 */
            if (!r->d[2]) {                     /* 0x0B1888 */
                wr8(m, effect + 0x28u, 3u);     /* 0x0B188A */
                r->a[7] += 4u;                 /* 0x0B1890 */
                return 0;
            }
        }
    }
    wr16(m, effect + 0xAu, y + 8u);             /* 0x0B1892 */
    if (rd8(m, effect + 3u) & 0x20u)            /* 0x0B1896-0x0B189C */
        return release_effect(m, r);           /* 0x0B189E */
    r->a[7] += 4u;                              /* 0x0B18BE */
    return 0;
}
