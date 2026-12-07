/* ROM 0x0C6590: advance a scrolling layer and unpack newly visible tile strips. */
#include "ea_auto.h"

static uint32_t swap_words(uint32_t value)
{
    return (value << 16) | (value >> 16);
}

/* 0x0C63C8 / 0x0C6492: insert the variable coordinate in the tile address. */
static void insert_coordinate(f3regs_t *r, unsigned row)
{
    if (row)
        r->d[1] = (r->d[1] & ~0xFCu) | ((r->d[0] & 0x3Fu) << 2); /* bfins d0,d1{24:6}: bits 7..2 */
    else
        r->d[0] = (r->d[0] & ~0x1F00u) | ((r->d[1] & 0x1Fu) << 8);
}

/* 0x0C63B4 / 0x0C647E: decode a column or row using the same RLE patterns. */
static void unpack_strip(const f3mem_t *m, f3regs_t *r, unsigned row)
{
    uint32_t a4 = r->a[4];
    push_movem(m, r, 0x0820u);
    r->a[0] = rd32(m, a4 + 4u);
    r->a[2] = 0x0C642Au;
    unsigned fixed = row ? 1u : 0u, variable = fixed ^ 1u;
    r->d[fixed] = set_word(r->d[fixed], row ? (r->d[1] & 0x1Fu) << 8
                                          : (r->d[0] & 0x3Fu) << 2);
    r->d[2] = row ? 21u : 16u;
    do {
        /* 0x0C63CC / 0x0C6496: a literal gives one full tile long. */
        insert_coordinate(r, row);
        uint16_t command = rd16(m, r->a[1]);
        r->a[1] += 2u;
        r->d[3] = set_word(r->d[3], command);
        if (!(command & 0x2000u)) {
            r->d[3] = set_word(swap_words(r->d[3]), rd16(m, r->a[1]));
            r->a[1] += 2u;
            r->d[variable] = set_word(r->d[variable], (uint16_t)(r->d[variable] + 1u));
            wr32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[fixed], r->d[3]);
        } else {
            /* 0x0C63E8 / 0x0C64B2: resolve the pattern through its ROM table. */
            uint16_t run = (uint16_t)((command & 0xFFu) - 1u);
            r->d[3] = set_word(r->d[3], run);
            r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - run));
            r->d[4] = set_word(r->d[4], (command >> 8) & 0x1Cu);
            uint32_t pattern = r->a[3] = rd32(m, r->a[2] + (uint16_t)r->d[4]);
            uint32_t add = row ? 0x0C64D6u : 0x0C640Cu;
            uint32_t xor = row ? 0x0C64E8u : 0x0C641Eu;
            push_long(m, r, add);
            push_long(m, r, xor);
            if (pattern == 0x0C644Au) {
                r->d[4] = 0;
                r->d[5] = 0;
            } else {
                if (pattern == 0x0C6472u || pattern == 0x0C646Au) {
                    r->d[4] = set_word(r->d[4], rd16(m, r->a[1]));
                    r->a[1] += 2u;
                } else {
                    r->d[4] = pattern == 0x0C645Au ? 1u :
                              pattern == 0x0C6462u ? UINT32_MAX : 0;
                }
                r->d[5] = rd32(m, r->a[1]);
                r->a[1] += 4u;
            }
            int use_xor = pattern == 0x0C6472u;
            if (use_xor)
                wr32(m, r->a[7] + 4u, xor);        /* 0x0C6476 */
            r->a[7] += 8u;

            /* 0x0C640C / 0x0C64D6: emit the seed then the delta-coded tiles. */
            for (;;) {
                r->d[variable] = set_word(r->d[variable], (uint16_t)(r->d[variable] + 1u));
                wr32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[fixed], r->d[5]);
                run = (uint16_t)(run - 1u);
                r->d[3] = set_word(r->d[3], run);
                if (run == 0xFFFFu)
                    break;
                uint32_t value = use_xor ? r->d[5] ^ r->d[4] : r->d[5] + r->d[4];
                r->d[5] = set_word(r->d[5], (uint16_t)value);
                insert_coordinate(r, row);
            }
        }
        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u));
    } while ((uint16_t)r->d[2] != 0xFFFFu);
    r->d[5] = rd32(m, r->a[7]);                     /* 0x0C63E2 / 0x0C64AC */
    r->a[3] = rd32(m, r->a[7] + 4u);
    r->a[7] += 12u;
}

/* 0x0C62E0 / 0x0C634A: advance the strip pointer and select its tile origin. */
static void next_strip(const f3mem_t *m, f3regs_t *r, unsigned row)
{
    uint32_t a4 = r->a[4];
    uint32_t offset = 4u * row;
    uint32_t fraction = a4 + 0x24u + offset;
    uint32_t streams = a4 + 0x2Cu + 8u * row;
    uint16_t x = rd16(m, a4 + 0x20u), y = rd16(m, a4 + 0x22u);
    int reverse = (int16_t)rd16(m, fraction) < 0;
    uint8_t direction = reverse ? 0xFFu : 1u;
    r->d[2] = (r->d[2] & ~0xFFu) | direction;
    if (direction != rd8(m, a4 + 2u + row)) {      /* 0x0C62F8 / 0x0C6362 */
        wr8(m, a4 + 2u + row, direction);
        uint32_t source = rd32(m, streams);
        wr32(m, streams + 4u, rd32(m, source));
        wr32(m, streams, source + 4u);
    }
    uint32_t source = rd32(m, streams + 4u);
    if (reverse)
        source -= 4u;
    r->a[1] = rd32(m, source);
    r->a[0] = source + (reverse ? 0 : 4u);
    wr32(m, streams + 4u, r->a[0]);
    r->d[0] = set_word(r->d[0], (uint16_t)(x + (row ? -1 : reverse ? -2 : 0x15)));
    r->d[1] = set_word(r->d[1], (uint16_t)(y + (row ? (reverse ? -2 : 0x10) : -1)));
    uint32_t tile = a4 + 0x20u + 2u * row;
    wr16(m, tile, (uint16_t)(rd16(m, tile) + (reverse ? -1 : 1)));
    wr16(m, fraction, (uint16_t)(rd16(m, fraction) + (reverse ? 16 : -16)));
    unpack_strip(m, r, row);
}

/* 0x0C6620 / 0x0C6650: multiply the signed word by the layer's scale. */
/* bftst (a3){d5:2} (extension 0x0942): a two-bit field at the signed bit offset in D5, counted from
 * the MSB of (a3). Returns the field: 0 = beq, bit 1 set = minus. */
static unsigned strip_field(const f3mem_t *m, uint32_t a3, uint32_t d5)
{
    int32_t off = (int32_t)d5;
    uint32_t ea = a3 + (uint32_t)(off >> 3);
    unsigned bit = (unsigned)off & 7u;
    unsigned v = ((unsigned)rd8(m, ea) << 8) | rd8(m, ea + 1u);

    return (v >> (14u - bit)) & 3u;
}

static uint32_t scaled(uint16_t position, uint32_t scale)
{
    return (uint32_t)(int32_t)(int16_t)position * scale;
}

int Ea_0C6590(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    if (!rd16(m, a5 + 0x1C3Cu)) {                 /* 0x0C6598 */
        r->d[6] = set_word(r->d[6], rd16(m, a5 + 0x1C3Au));
        r->d[5] = (rd16(m, a5 + 0x1BFEu) & 0x7FFFu) << 2;
        r->a[3] = rd32(m, a5 + 0x1BB8u);
        do {
            for (unsigned row = 0; row < 2; ++row) { /* 0x0C65AC / 0x0C65DC */
                uint32_t offset = 4u * row;
                r->d[0] = rd32(m, a4 + 8u + offset);
                if (r->d[0]) {
                    unsigned flags = strip_field(m, r->a[3], r->d[5]);
                    if (flags) {
                        if (flags & 2u)
                            r->d[0] = 0u - r->d[0];
                        uint32_t fraction = a4 + 0x24u + offset;
                        uint32_t position = a4 + 0x10u + offset;
                        wr32(m, fraction, rd32(m, fraction) + r->d[0]);
                        wr32(m, position, rd32(m, position) + r->d[0]);
                        int16_t step = (int16_t)rd16(m, fraction);
                        r->d[0] = set_word(r->d[0], (uint16_t)step);
                        if (step < (int16_t)rd16(m, 0x0C658Cu) ||
                            step > (int16_t)rd16(m, 0x0C658Eu)) {
                            push_long(m, r, row ? 0x0C660Au : 0x0C65DAu);
                            next_strip(m, r, row);
                        }
                    }
                }
                r->d[5] += 2u;
            }
            r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] - 1u));
        } while ((uint16_t)r->d[6] != 0xFFFFu);
        wr16(m, a4 + 0x1Cu, rd16(m, a4 + 0x10u));   /* 0x0C6610 */
        wr16(m, a4 + 0x1Eu, rd16(m, a4 + 0x14u));
    } else {                                       /* 0x0C6620 */
        uint32_t x = scaled(rd16(m, a5 + 0x1BF6u), rd32(m, a4 + 8u));
        uint32_t y = scaled(rd16(m, a5 + 0x1BF8u), rd32(m, a4 + 12u));
        wr16(m, a4 + 0x1Cu, (uint16_t)((x + 0x8000u) >> 16));
        wr16(m, a4 + 0x1Eu, (uint16_t)((y + 0x8000u) >> 16));
    }

    /* 0x0C6650: apply the camera and layer offsets. */
    uint16_t x = (uint16_t)(rd16(m, a5 + 0x1C0Au) + rd16(m, a5 + 0x1C0Eu));
    uint16_t y = (uint16_t)(rd16(m, a5 + 0x1C0Cu) + rd16(m, a5 + 0x1C10u)
                          + rd16(m, a5 + 0x1C12u));
    r->d[0] = swap_words(scaled(x, rd32(m, a4 + 8u)));
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + rd16(m, a4 + 0x18u)));
    wr16(m, a4 + 0x1Cu, (uint16_t)(rd16(m, a4 + 0x1Cu) + r->d[0]));
    r->d[0] = swap_words(scaled(y, rd32(m, a4 + 12u)));
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + rd16(m, a4 + 0x1Au)));
    wr16(m, a4 + 0x1Eu, (uint16_t)(rd16(m, a4 + 0x1Eu) + r->d[0]));
    r->a[7] += 4u;                                  /* 0x0C6688 */
    return 0;
}
