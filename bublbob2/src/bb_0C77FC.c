/* ROM 0x0C77FC: move the effect down one pixel or signal its parent when the sampled cell is clear.
 * Stack fix: the ROM computes the row/column in d0, and 0x2160 saves d0, so track
 * d0 (column, then row, then the result) in read_cell. */
#include "bb_auto.h"

/* ROM 0x002160: return the map byte at row * 36 + column in the result word. */
static void map_cell(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x0101u); /* 0x002160 */
    uint32_t base = rd32(m, sp + 4u); /* 0x002164 */
    uint16_t index = (uint16_t)(36u * rd16(m, sp + 10u) + rd16(m, sp + 12u)); /* 0x002168–0x002170 */
    wr16(m, sp + 8u, rd8(m, base + (uint32_t)(int32_t)(int16_t)index)); /* 0x002174–0x00217C */
    r->a[7] = sp + 4u; /* 0x002180–0x002184 */
}

static uint16_t read_cell(const f3mem_t *m, f3regs_t *r, uint16_t row, uint16_t col, uint32_t ret)
{
    r->d[0] = set_word(r->d[0], col); /* 0x0C7810–0x0C7818: d0 = column */
    push_word(m, r, col);
    r->d[0] = set_word(r->d[0], row); /* 0x0C781A–0x0C7822: d0 = row (0x2160 saves d0) */
    push_word(m, r, row);
    push_word(m, r, 0u);
    push_long(m, r, r->a[5] - 0xAD8u);
    push_long(m, r, ret);
    map_cell(m, r);
    uint16_t value = rd16(m, r->a[7] + 4u);
    r->d[0] = set_word(r->d[0], value); /* 0x0C7832 move.w $4(a7),d0 */
    r->a[7] += 10u;
    return value;
}

int Bb_0C77FC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x0100u); /* 0x0C77FC */
    uint32_t effect = r->a[6];

    uint32_t parent = r->a[0] = rd32(m, effect + 0x30u); /* 0x0C7800 */
    wr8(m, effect + 0x1u, rd8(m, effect + 0x1u) | 0x80u); /* 0x0C7804 */
    wr8(m, effect + 0x2u, rd8(m, effect + 0x2u) | 0x40u); /* 0x0C780A */
    uint16_t col = (uint16_t)((rd16(m, effect + 6u) >> 3) - 2u);
    uint16_t row = (uint16_t)((rd16(m, effect + 0xAu) >> 3) - 3u);
    uint16_t cell = read_cell(m, r, row, col, 0x0C7832u); /* 0x0C7810–0x0C783A */
    r->d[0] = set_word(r->d[0], cell); /* 0x0C7832 */
    if (!cell) { /* 0x0C783C */
        wr32(m, r->a[4], 0x0C786Cu); /* 0x0C783E */
        wr8(m, parent + 0x6Du, rd8(m, parent + 0x6Du) | 0x08u); /* 0x0C7844 */
        wr16(m, parent + 0x70u, rd16(m, effect + 0xAu)); /* 0x0C784A–0x0C7850 */
    } else {
        wr16(m, effect + 0xAu, rd16(m, effect + 0xAu) + 1u); /* 0x0C7852 */
    }
    wr8(m, effect + 0xEu, rd8(m, parent + 0xEu)); /* 0x0C7856 */
    if (!rd16(m, parent + 0x3Eu)) /* 0x0C785C–0x0C7864 */
        wr32(m, effect, 0u);
    /* 0x0C7866 restore saved registers and return. */
    r->a[0] = rd32(m, r->a[7] + 0u);
    r->a[7] = sp + 4u;
    return 0;
}
