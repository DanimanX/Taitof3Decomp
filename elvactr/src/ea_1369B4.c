/* ROM 0x1369B4: generate the two slopes of a scanline scroll table. */
#include "ea_auto.h"

/* 0x1369DA, 0x136A0E, 0x136A44, 0x136A72: update the low nine bits per row. */
static void fill_slope(const f3mem_t *m, f3regs_t *r, uint32_t start,
                       uint32_t delta, int backward)
{
    r->d[2] = start;
    do {
        r->d[2] += delta;
        r->d[3] = (r->d[2] << 16) | ((r->d[2] >> 16) & 0x1FFu);
        if (backward)
            r->a[0] -= 2u;
        r->d[4] = set_word(r->d[4], rd16(m, r->a[0]) & 0xFE00u);
        r->d[3] |= (uint16_t)r->d[4];
        wr16(m, r->a[0], r->d[3]);
        if (!backward)
            r->a[0] += 2u;
        r->d[1] = set_word(r->d[1], r->d[1] - 1u);
    } while ((uint16_t)r->d[1] != 0xFFFFu);
}

int Ea_1369B4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    r->d[0] = (uint32_t)rd16(m, a5 + 0x3700u) << 8;
    int16_t center = (int16_t)rd16(m, a5 + 0x36FCu);
    int16_t left_count = (int16_t)(center - 0x23);
    int16_t right_count = (int16_t)(0xAC - center);

    if (!rd16(m, a5 - 0x7EC2u)) {                   /* 0x1369C4 */
        uint32_t split = 0x624432u + (uint32_t)(center * 2);
        r->a[0] = split;
        r->d[1] = set_word(r->d[1], left_count);
        if (left_count >= 0)
            fill_slope(m, r, 0, r->d[0], 1);
        r->a[0] = split;                            /* 0x1369F2 */
        r->d[1] = set_word(r->d[1], right_count);
        if (right_count >= 0)
            fill_slope(m, r, 0xFFFF8000u, 0u - r->d[0], 0);
    } else {                                       /* 0x136A28 */
        uint32_t split = 0x624402u + (uint32_t)(center * 2);
        r->a[0] = split;
        if (center <= 0xAC) {
            r->d[1] = set_word(r->d[1], right_count);
            fill_slope(m, r, 0x8000u, r->d[0], 0);
        }
        r->a[0] = split;                            /* 0x136A5C */
        r->d[1] = set_word(r->d[1], left_count);
        if (left_count >= 0)
            fill_slope(m, r, 0, 0u - r->d[0], 1);
    }

    r->a[7] += 4u;                                  /* 0x136A26, 0x136A8A */
    return 0;
}
