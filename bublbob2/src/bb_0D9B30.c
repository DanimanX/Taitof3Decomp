#include "bb_auto.h"

/* ROM 0x002160: read a cell from the 36-column collision map. */
static uint16_t map_cell(const f3mem_t *m, uint32_t map, uint16_t row, uint16_t column)
{
    uint16_t index = (uint16_t)((uint32_t)row * 0x24u + column); /* 0x002168-0x002170 */
    return rd8(m, map + (uint32_t)(int32_t)(int16_t)index);      /* 0x002174-0x002184 */
}

/* ROM 0x0D9B30: turn at a wall or schedule a hop when the floor test permits. */
int Bb_0D9B30(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t direction = rd8(m, a6 + 0x66u);          /* 0x0D9B30-0x0D9B34 */
    if (rd8(m, a6 + 1u) & (direction ? 8u : 4u)) {   /* 0x0D9B38-0x0D9B3E, 0x0D9B9A-0x0D9BA0 */
        wr8(m, a6 + 0x66u, direction ^ 1u);          /* 0x0D9B40, 0x0D9BA2 */
        wr8(m, a6 + 0x6Au, (uint8_t)(rd8(m, a6 + 0x6Au) + 1u)); /* 0x0D9B46, 0x0D9BA8 */
    } else {
        uint8_t delay = rd8(m, a6 + 0x6Bu);           /* 0x0D9B4C-0x0D9B50, 0x0D9BAE-0x0D9BB2 */
        if (delay != 0u) {
            wr8(m, a6 + 0x6Bu, (uint8_t)(delay - 1u)); /* 0x0D9BFA */
        } else {
            uint16_t col = (uint16_t)((rd16(m, a6 + 6u) >> 3) - 2u);   /* 0x0D9B54-0x0D9B5C, 0x0D9BB4-0x0D9BBC */
            uint16_t row = (uint16_t)((rd16(m, a6 + 0xAu) >> 3) - 1u); /* 0x0D9B5E-0x0D9B66, 0x0D9BBE-0x0D9BC6 */
            uint16_t tile = map_cell(m, r->a[5] - 0xAD8u, row, col); /* 0x0D9B68-0x0D9B7A, 0x0D9BC8-0x0D9BDA */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | tile;
            if (tile != 0u || (rd8(m, a6 + 2u) & 2u) == 0u) { /* 0x0D9B7E-0x0D9B8A, 0x0D9BDE-0x0D9BEA */
                wr8(m, a6 + 0x6Cu, 1u);              /* 0x0D9B8C, 0x0D9BEC */
                wr8(m, a6 + 0x6Bu, 0xAu);            /* 0x0D9B92, 0x0D9BF2 */
            }
        }
    }
    r->a[7] += 4u;                                   /* 0x0D9B4A-0x0D9BFE: branch RTS */
    return 0;
}
