/* ROM 0x070950: distance from rounded coordinate differences. */
#include "kk_auto.h"

/* Round both coordinates to the selected grid, then index 64 two-byte cells per row. */
static void grid(f3regs_t *r, uint16_t x, uint16_t y, unsigned shift)
{
    uint16_t bias = (uint16_t)((1u << shift) >> 1);
    x = (uint16_t)(x + bias) >> shift;
    y = (uint16_t)(y + bias) >> shift;
    r->d[3] = set_word(r->d[3], (uint16_t)(y << (shift ? 7 : 6)));
    r->d[2] = set_word(r->d[2], (uint16_t)((y * 64u + x) * 2u));
}

int Kk_070950(const f3mem_t *m, f3regs_t *r)
{
    uint16_t x, y, size, offset;
    uint32_t table;
    r->a[0] = 0x00070AC0u; /* 0x070950 */
    x = (uint16_t)(r->d[2] - r->d[0]); /* 0x070954 */
    if (x & 0x8000u) x = (uint16_t)-x; /* 0x070956..0x070958 */
    y = (uint16_t)(r->d[3] - r->d[1]); /* 0x07095A */
    if (y & 0x8000u) y = (uint16_t)-y; /* 0x07095C..0x07095E */
    table = 0x00070980u;
    size = x > y ? x : y; /* 0x070960..0x070968 */
    size += 32u; /* 0x07096A..0x07096A */
    if (size >= 4096u) { /* 0x07096E..0x070972 */
        r->d[2] = set_word(r->d[2], x);
        r->d[3] = set_word(r->d[3], y);
        r->d[0] = r->d[1] = 0xFFFFFFFFu; /* 0x07094A..0x07094C */
        r->a[7] += 4u; /* 0x07094E */
        return 0;
    }
    offset = rd16(m, table + 2u * (size >> 6)); /* 0x070974..0x070978 */
    r->d[0] = set_word(r->d[0], offset);
    switch (table + offset) { /* 0x07097C..0x07097C */
    case 0x00070A00u:
        grid(r, x, y, 0); /* 0x070A00..0x070A04 */
        r->d[1] = (uint32_t)rd8(m, r->a[0] + (int16_t)r->d[2] + 1u) << 0; /* 0x070A06..0x070A08 */
        r->a[7] += 4u; /* 0x070A0C */
        return 0;
    case 0x00070A0Eu:
        grid(r, x, y, 1); /* 0x070A0E..0x070A1C */
        r->d[1] = (uint32_t)rd8(m, r->a[0] + (int16_t)r->d[2] + 1u) << 1; /* 0x070A1E..0x070A24 */
        r->a[7] += 4u; /* 0x070A26 */
        return 0;
    case 0x00070A28u:
        grid(r, x, y, 2); /* 0x070A28..0x070A38 */
        r->d[1] = (uint32_t)rd8(m, r->a[0] + (int16_t)r->d[2] + 1u) << 2; /* 0x070A3A..0x070A42 */
        r->a[7] += 4u; /* 0x070A44 */
        return 0;
    case 0x00070A46u:
        grid(r, x, y, 3); /* 0x070A46..0x070A56 */
        r->d[1] = (uint32_t)rd8(m, r->a[0] + (int16_t)r->d[2] + 1u) << 3; /* 0x070A58..0x070A62 */
        r->a[7] += 4u; /* 0x070A64 */
        return 0;
    case 0x00070A66u:
        grid(r, x, y, 4); /* 0x070A66..0x070A76 */
        r->d[1] = (uint32_t)rd8(m, r->a[0] + (int16_t)r->d[2] + 1u) << 4; /* 0x070A78..0x070A7E */
        r->a[7] += 4u; /* 0x070A80 */
        return 0;
    case 0x00070A82u:
        grid(r, x, y, 5); /* 0x070A82..0x070A96 */
        r->d[1] = (uint32_t)rd8(m, r->a[0] + (int16_t)r->d[2] + 1u) << 5; /* 0x070A98..0x070A9E */
        r->a[7] += 4u; /* 0x070AA0 */
        return 0;
    case 0x00070AA2u:
        grid(r, x, y, 6); /* 0x070AA2..0x070AB4 */
        r->d[1] = (uint32_t)rd8(m, r->a[0] + (int16_t)r->d[2] + 1u) << 6; /* 0x070AB6..0x070ABC */
        r->a[7] += 4u; /* 0x070ABE */
        return 0;
    default: return -1;
    }
}
