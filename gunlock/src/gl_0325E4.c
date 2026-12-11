/* ROM 0x0325E4: scale signed sprite offsets by packed D4 factors, pack (X,Y), and emit sprite strip. */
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

/* ROM 0x032758 / 0x033B54 / 0x0330F8 / 0x0345BA: emit sprite strip from A4 descriptor. */
static int emit_strip(const f3mem_t *m, f3regs_t *r, unsigned orientation)
{
    uint8_t height = rd8(m, r->a[4]++);
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | height;
    unsigned flip_bits = ((orientation & 1u) << 1) | (orientation >> 1);
    uint16_t attributes = (uint16_t)(0x800u + flip_bits * 0x100u);
    uint16_t first_row = (uint16_t)(0x7400u | (flip_bits << 8));
    uint16_t first_col = (uint16_t)(0xC400u | (flip_bits << 8));
    uint16_t next_row = (uint16_t)(0x7C00u | (flip_bits << 8));
    uint16_t next_col = (uint16_t)(0xCC00u | (flip_bits << 8));

    if ((int8_t)height < 0) {
        uint8_t size = rd8(m, r->a[4]);
        if (orientation >= 2u)
            ++r->a[4];
        uint16_t available = (uint16_t)(r->a[0] - 8u * size - rd16(m, r->a[5] + 0x6206u));
        r->d[0] = available;
        if ((int16_t)available < 0) {
            r->a[7] += 4u;                               /* 0x032650 */
            return 0;
        }
        r->d[5] = set_word(r->d[5], r->d[5] & 0xFFu);
        r->d[6] = set_word(r->d[6], height & 0x7Fu);
        unsigned shape = height & 0x7Fu;
        if (shape != 0u && orientation < 2u) {
            r->d[7] = rd8(m, r->a[4]++);
            r->a[4] += r->d[7];
        }
        if (shape >= 25u)
            return -1;
        unsigned width = shape / 5u, rows = shape % 5u;
        if (width == 0u || rows == 0u) {
            uint32_t tile_address = r->a[4] + (orientation < 2u ? 1u : 0u);
            return emit_last(m, r, (uint16_t)(attributes & 0x300u), rd16(m, tile_address));
        }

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

    uint8_t width = rd8(m, r->a[4]++);
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | width;
    int16_t offset = (int16_t)rd16(m, r->a[4]);
    int mixed = height != 0u && width != 0u;
    int offset_after_check = orientation == 0u || (orientation == 1u && height != 0u) ||
                             (orientation == 2u && height == 0u);
    if (!offset_after_check)
        r->a[4] += 2u;

    uint16_t available = (uint16_t)(r->a[0] - (uint32_t)(uint16_t)offset * 8u -
                                    rd16(m, r->a[5] + 0x6206u));
    r->d[0] = set_word(r->d[0], available);
    if ((int16_t)available < 0) {
        r->a[7] += 4u;                                   /* 0x032650 */
        return 0;
    }
    if (offset_after_check)
        r->a[4] += 2u + (uint32_t)(int32_t)offset;

    r->d[5] = set_word(r->d[5], r->d[5] & 0xFFu);
    if (!mixed) {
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

int Gl_0325E4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = 0x00035050u;                           /* 0x0325E4 lea.l $35050(pc),a2 */
    uint32_t a3 = a2;                                    /* 0x0325E8 lea.l (a2),a3 */
    uint16_t d0w;
    int16_t idx;
    uint16_t d1w;
    uint32_t d1;
    uint32_t desc;
    uint32_t rotated;
    uint16_t offset;

    d0w = (uint8_t)r->d[4];                              /* 0x0325EA..0325EC moveq #$0,d0 ; move.b d4,d0 */
    d0w = (uint16_t)(d0w << 6);                          /* 0x0325EE lsl.w #$6,d0 */
    a2 += (uint32_t)(int32_t)(int16_t)d0w;               /* 0x0325F0 adda.w d0,a2 */
    r->a[2] = a2;

    d0w = (uint16_t)(r->d[4] & 0xFF00u);                 /* 0x0325F2..0325F4 move.w d4,d0 ; clr.b d0 */
    d0w >>= 2;                                           /* 0x0325F6 lsr.w #$2,d0 */
    a3 += (uint32_t)(int32_t)(int16_t)d0w;               /* 0x0325F8 adda.w d0,a3 */
    r->a[3] = a3;

    {
        int16_t disp = (int16_t)rd16(m, 0x00034F50u + (uint32_t)(int32_t)(int16_t)r->d[6] * 2u);
        r->a[1] += (uint32_t)(int32_t)disp;              /* 0x0325FA adda.w $2954(pc,d6.w*2),a1 */
    }

    idx = (int16_t)(int8_t)rd8(m, r->a[1]++);            /* 0x032602..032604 move.b (a1)+,d1 ; ext.w d1 */
    if (idx >= 0) {                                      /* 0x032606 bmi.b $3260e */
        d1w = rd16(m, a2 + (uint32_t)(int32_t)idx * 2u); /* 0x032608 move.w (a2,d1.w*2),d1 */
    } else {
        idx = (int16_t)(-idx);                           /* 0x03260E neg.w d1 */
        d1w = rd16(m, a2 + (uint32_t)(int32_t)idx * 2u); /* 0x032610 move.w (a2,d1.w*2),d1 */
        d1w = (uint16_t)(0u - d1w);                      /* 0x032614 neg.w d1 */
    }
    d1w = (uint16_t)(d1w + (uint16_t)r->d[3]);           /* 0x032616 add.w d3,d1 */
    d1 = ((uint32_t)d1w << 16) | (r->d[1] >> 16);        /* 0x032618 swap d1 */

    idx = (int16_t)(int8_t)rd8(m, r->a[1]++);            /* 0x03261A..03261C move.b (a1)+,d1 ; ext.w d1 */
    if (idx >= 0) {                                      /* 0x03261E bmi.b $32626 */
        d1w = rd16(m, a3 + (uint32_t)(int32_t)idx * 2u); /* 0x032620 move.w (a3,d1.w*2),d1 */
    } else {
        idx = (int16_t)(-idx);                           /* 0x032626 neg.w d1 */
        d1w = rd16(m, a3 + (uint32_t)(int32_t)idx * 2u); /* 0x032628 move.w (a3,d1.w*2),d1 */
        d1w = (uint16_t)(0u - d1w);                      /* 0x03262C neg.w d1 */
    }
    d1w = (uint16_t)(d1w + (uint16_t)r->d[2]);           /* 0x03262E add.w d2,d1 */
    d1 = (d1 & 0xFFFF0000u) | d1w;
    r->d[1] = d1 & 0x0FFF0FFFu;                          /* 0x032630 andi.l #$fff0fff,d1 */

    desc = rd32(m, r->a[1]);                             /* 0x032636 move.l (a1),d6 */
    r->d[6] = desc & 0x00FFFFFFu;                        /* 0x03263A andi.l #$ffffff,d6 */
    r->a[4] = r->d[6];                                   /* 0x032640 movea.l d6,a4 */
    rotated = (desc << 4) | (desc >> 28);                /* 0x032642 rol.l #$4,d0 */
    offset = (uint16_t)(rotated & 0x000Cu);              /* 0x032644 andi.w #$c,d0 */
    r->d[0] = set_word(rotated, offset);
    return emit_strip(m, r, offset / 4u);                /* 0x032648 jmp ([$32748,pc,d0.w]) */
}
