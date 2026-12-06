/* ROM 0x0C76FC: select the moving or descending effect state using the current and next map cells.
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
    r->d[0] = set_word(r->d[0], col); /* 0x0C7704–0x0C770C: d0 = column */
    push_word(m, r, col);
    r->d[0] = set_word(r->d[0], row); /* 0x0C770E–0x0C7716: d0 = row (the 0x2160 save stores it) */
    push_word(m, r, row);
    push_word(m, r, 0u);
    push_long(m, r, r->a[5] - 0xAD8u);
    push_long(m, r, ret);
    map_cell(m, r);
    uint16_t value = rd16(m, r->a[7] + 4u);
    r->d[0] = set_word(r->d[0], value); /* 0x0C7726 move.w $4(a7),d0 */
    r->a[7] += 10u;
    return value;
}

int Bb_0C76FC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x0101u); /* 0x0C76FC */
    uint32_t effect = r->a[6];

    r->a[0] = rd32(m, effect + 0x30u); /* 0x0C7700 */
    uint16_t col = (uint16_t)((rd16(m, effect + 6u) >> 3) - 2u);
    uint16_t row = (uint16_t)((rd16(m, effect + 0xAu) >> 3) - 2u);
    uint32_t next = 0x0C77FCu; /* 0x0C7770 */
    if (read_cell(m, r, row, col, 0x0C7726u)) { /* 0x0C7704–0x0C7730 */
        int ahead = (rd32(m, effect + 0x2Cu) >> 31) ? -1 : 1; /* 0x0C7732–0x0C7748 */
        if (read_cell(m, r, row, (uint16_t)(col + ahead), 0x0C7764u)) /* 0x0C774A–0x0C776E */
            next = 0x0C77A6u; /* 0x0C7778 */
    }
    wr32(m, r->a[4], next); /* 0x0C7770–0x0C777E */
    /* The blocks above both branch directly to 0x0C77A0. */
    /* 0x0C77A0 restore saved registers and return. */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;
    return 0;
}
