/* ROM 0x0326FA: Map signed sprite offsets through coordinate tables and emit the oriented strip. */
#include "gl_auto.h"

enum tile_order {
    TILE_PREDECREMENT,
    TILE_POSTINCREMENT,
    TILE_CURRENT
};

static uint16_t take_tile(const f3mem_t *m, f3regs_t *r, enum tile_order order)
{
    if (order == TILE_PREDECREMENT)
        r->a[4] -= 2u;
    uint16_t tile = rd16(m, r->a[4]);
    if (order == TILE_POSTINCREMENT)
        r->a[4] += 2u;
    return tile;
}

static void emit_link(const f3mem_t *m, f3regs_t *r, uint16_t link, enum tile_order order)
{
    r->a[0] -= 8u;
    wr16(m, r->a[0], link);
    r->a[0] -= 8u;
    wr16(m, r->a[0], take_tile(m, r, order));
}

static int emit_last(const f3mem_t *m, f3regs_t *r, uint16_t attributes, uint16_t tile)
{
    r->a[0] -= 8u;
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] | attributes));
    wr16(m, r->a[0], (uint16_t)r->d[5]);
    r->a[0] -= 4u;
    wr32(m, r->a[0], r->d[1]);
    r->a[0] -= 2u;
    wr16(m, r->a[0], (uint16_t)r->d[4]);
    r->a[0] -= 2u;
    wr16(m, r->a[0], tile);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x032758: Emit an unflipped strip. */
/* ROM 0x033B54: Emit a horizontally flipped strip. */
/* 0x0330F8 (no capture reaches it yet, not counted): vertically flipped strip. */
/* 0x0345BA (no capture reaches it yet, not counted): strip flipped along both axes. */
static int emit_strip(const f3mem_t *m, f3regs_t *r, unsigned orientation)
{
    /* 0x032758 / 0x033B54 / 0x0330F8 / 0x0345BA */
    uint8_t height = rd8(m, r->a[4]++);
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | height;
    unsigned flip_bits = ((orientation & 1u) << 1) | (orientation >> 1);
    uint16_t attributes = (uint16_t)(0x800u + flip_bits * 0x100u);
    uint16_t first_row = (uint16_t)(0x7400u | (flip_bits << 8));
    uint16_t first_col = (uint16_t)(0xC400u | (flip_bits << 8));
    uint16_t next_row = (uint16_t)(0x7C00u | (flip_bits << 8));
    uint16_t next_col = (uint16_t)(0xCC00u | (flip_bits << 8));

    /* 0x032854 / 0x033C5E / 0x033200 / 0x0346B0: compact strip format. */
    if ((int8_t)height < 0) {
        uint8_t size = rd8(m, r->a[4]);
        if (orientation >= 2u)
            ++r->a[4];
        uint16_t available = (uint16_t)(r->a[0] - 8u * size - rd16(m, r->a[5] + 0x6206u));
        r->d[0] = available;
        if ((int16_t)available < 0) {
            r->a[7] += 4u; /* 0x032650 */
            return 0;
        }
        r->d[5] = set_word(r->d[5], r->d[5] & 0xFFu);
        r->d[6] = set_word(r->d[6], height & 0x7Fu);
        unsigned shape = height & 0x7Fu;
        if (shape != 0u && orientation < 2u) {
            /* 0x032870–0x032874 / 0x033C7A–0x033C7E */
            r->d[7] = rd8(m, r->a[4]++);
            r->a[4] += r->d[7];
        }
        /* 0x032876 / 0x033C80 / 0x03321C / 0x0346CC: each 5-entry group shares a width. */
        if (shape >= 25u)
            return -1; /* No capture reaches a shape beyond the 25-entry tables. */
        unsigned width = shape / 5u, rows = shape % 5u;
        if (width == 0u || rows == 0u) {
            /* 0x0328E2–0x0328EE / 0x033CEC–0x033CFC / 0x033288–0x033296 / 0x034738–0x034746 */
            uint32_t tile_address = r->a[4] + (orientation < 2u ? 1u : 0u);
            return emit_last(m, r, (uint16_t)(attributes & 0x300u), rd16(m, tile_address));
        }

        /* 0x032F86 / 0x033088 / 0x03442A: compact tile runs with fixed loop bounds. */
        int row_size = (int)(2u * (width + 1u));
        if (orientation == 1u)
            r->a[4] -= (uint32_t)row_size;
        else if (orientation == 2u)
            r->a[4] += (uint32_t)row_size;
        enum tile_order order = (orientation == 0u || orientation == 2u) ?
                                TILE_PREDECREMENT : TILE_POSTINCREMENT;
        emit_link(m, r, first_row, order);
        for (unsigned col = 1; col < width; ++col)
            emit_link(m, r, next_row, order);
        for (unsigned row = 0; row < rows; ++row) {
            emit_link(m, r, next_col, order);
            if (orientation == 1u)
                r->a[4] -= (uint32_t)(2 * row_size);
            else if (orientation == 2u)
                r->a[4] += (uint32_t)(2 * row_size);
            for (unsigned col = 0; col < width; ++col)
                emit_link(m, r, next_row, order);
        }
        if (order == TILE_POSTINCREMENT)
            order = TILE_CURRENT;
        return emit_last(m, r, attributes, take_tile(m, r, order));
    }

    /* 0x032762 / 0x033B5E / 0x033102 / 0x0345C4 and the width loads for height zero. */
    uint8_t width = rd8(m, r->a[4]++);
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | width;
    int16_t offset = (int16_t)rd16(m, r->a[4]);
    int mixed = height != 0u && width != 0u;
    int offset_after_check = orientation == 0u || (orientation == 1u && height != 0u) ||
                             (orientation == 2u && height == 0u);
    if (!offset_after_check)
        r->a[4] += 2u;

    /* 0x032766–0x032776 / 0x033B62–0x033B76 / 0x033106–0x033112 / 0x0345C8–0x0345D4. */
    uint16_t available = (uint16_t)(r->a[0] - (uint32_t)(uint16_t)offset * 8u -
                                    rd16(m, r->a[5] + 0x6206u));
    r->d[0] = set_word(r->d[0], available);
    if ((int16_t)available < 0) {
        r->a[7] += 4u; /* 0x032650 */
        return 0;
    }
    if (offset_after_check)
        r->a[4] += 2u + (uint32_t)(int32_t)offset;

    r->d[5] = set_word(r->d[5], r->d[5] & 0xFFu);
    if (!mixed) {
        /* 0x0327C6–0x032852 / 0x033BD2–0x033C5C / 0x033174–0x0331FE / 0x034626–0x0346AE. */
        enum tile_order order = offset_after_check ? TILE_PREDECREMENT : TILE_POSTINCREMENT;
        int vertical = height != 0u;
        unsigned reg = vertical ? 6u : 7u;
        uint16_t count = (uint16_t)((vertical ? height : width) - 2u);
        emit_link(m, r, vertical ? first_col : first_row, order);
        r->d[reg] = set_word(r->d[reg], count);
        while ((int16_t)count >= 0) {
            emit_link(m, r, vertical ? next_col : next_row, order);
            count = (uint16_t)(count - 1u);
            r->d[reg] = set_word(r->d[reg], count);
        }
        if (!offset_after_check && (orientation != 2u || !vertical))
            order = TILE_CURRENT;
        return emit_last(m, r, attributes, take_tile(m, r, order));
    }

    /* 0x032778–0x0327C4 / 0x033B78–0x033BD0 / 0x033116–0x033172 / 0x0345D8–0x034624. */
    int stride = 0;
    if (orientation == 1u || orientation == 2u) {
        uint32_t palette = r->d[5];
        unsigned row_size = 2u * (width + 1u);
        stride = orientation == 1u ? -(int)(2u * row_size) : (int)(2u * row_size);
        r->a[4] += orientation == 1u ? 0u - row_size : row_size;
        r->d[5] = (palette << 16) | (2u * row_size);
    }

    enum tile_order order = (orientation == 0u || orientation == 2u) ? TILE_PREDECREMENT : TILE_POSTINCREMENT;
    emit_link(m, r, first_row, order);
    r->d[6] = set_word(r->d[6], height);
    r->d[7] = set_word(r->d[7], (uint16_t)(width - 1u));
    r->d[0] = set_word(r->d[0], (uint16_t)(width - 2u));

    for (unsigned row = 0; row <= height; ++row) {
        if (row != 0u) {
            emit_link(m, r, next_col, order);
            r->a[4] += (uint32_t)stride;
        }
        unsigned remaining = row == 0u ? width - 1u : width;
        for (unsigned col = 0; col < remaining; ++col)
            emit_link(m, r, next_row, order);
        r->d[6] = set_word(r->d[6], (uint16_t)(height - row - 1u));
    }
    r->d[0] = set_word(r->d[0], 0xFFFFu);
    if (orientation == 1u || orientation == 2u)
        r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);
    if (orientation == 1u)
        order = TILE_CURRENT;
    return emit_last(m, r, attributes, take_tile(m, r, order));
}

static uint16_t coordinate_offset(const f3mem_t *m, uint32_t table, int offset)
{
    unsigned index = (unsigned)(offset < 0 ? -offset : offset);
    uint16_t value = rd16(m, table + 2u * index);
    return offset < 0 ? (uint16_t)(0u - value) : value;
}

int Gl_0326FA(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0326FA–0x03270E: Decode the horizontal offset and put X in the high word. */
    int x_index = (int8_t)rd8(m, r->a[1]++);
    uint16_t x = (uint16_t)(r->d[3] + coordinate_offset(m, r->a[2], x_index));
    /* 0x032712–0x032728: Decode the vertical offset and pack the two 12-bit coordinates. */
    int y_index = (int8_t)rd8(m, r->a[1]++);
    uint16_t y = (uint16_t)(r->d[2] + coordinate_offset(m, r->a[3], y_index));
    r->d[1] = ((uint32_t)x << 16 | y) & 0x0FFF0FFFu;

    /* 0x03272E–0x032740: Decode the descriptor address and orientation. */
    uint32_t descriptor = rd32(m, r->a[1]);
    r->a[1] += 4u;
    r->d[6] = descriptor & 0xFFFFFFu;
    r->a[4] = r->d[6];
    uint32_t rotated = (descriptor << 4) | (descriptor >> 28);
    uint16_t offset = (uint16_t)(rotated & 0xCu);
    r->d[0] = set_word(rotated, offset);
    return emit_strip(m, r, offset / 4u);
}
