/* ROM 0x0191F0: initialize the layer and apply its first tilemap update. */
#include "gl_auto.h"

/* ROM 0x0024A4: clear a rectangle of tilemap entries with row stride $100. */
static void clear_tile_rectangle(const f3mem_t *m, f3regs_t *r)
{
    uint32_t row_addr = r->a[0];
    uint32_t end_addr = row_addr;
    unsigned width = (uint16_t)r->d[0] + 1u;              /* 0x0024AA */
    unsigned height = (uint16_t)r->d[1] + 1u;             /* 0x0024A8, 0x0024B8, 0x0024BA */

    push_word(m, r, (uint16_t)r->d[2]);                   /* 0x0024A4 */
    r->d[2] = 0u;                                        /* 0x0024A6 */
    for (unsigned row = 0; row < height; ++row) {
        end_addr = row_addr;                             /* 0x0024AC */
        for (unsigned col = 0; col < width; ++col) {      /* 0x0024B0 */
            wr32(m, end_addr, 0u);                        /* 0x0024AE */
            end_addr += 4u;
        }
        row_addr += 0x100u;                              /* 0x0024B4 */
    }
    r->d[1] = 0xFFFFFFFFu;                               /* 0x0024B8, 0x0024BA */
    r->a[0] = row_addr;
    r->a[1] = end_addr;
    r->d[2] = rd16(m, r->a[7]);                          /* 0x0024BE */
    r->a[7] += 2u;
    r->a[7] += 4u;                                       /* 0x0024C0 */
}

static int update_initial_tiles(const f3mem_t *m, f3regs_t *r)
{
    uint32_t layer = r->a[4];
    int16_t delta = (int16_t)(rd16(m, layer + 0x18u) -
                              rd16(m, layer + 0x1Au));   /* 0x01310A, 0x01310E */
    r->d[0] = set_word(r->d[0], (uint16_t)delta);
    if (delta < 0x40) {                                   /* 0x013112, 0x013116 */
        /* 0x013118 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                                    /* 0x013118 */
        return 0;
    }

    /* ROM 0x01311A: apply the initial clear commands from the layer's tile script. */
    int32_t layer_index = (int16_t)rd16(m, layer + 4u);    /* 0x01311A */
    uint32_t base = rd32(m, 0x0131D8u + (uint32_t)(layer_index * 4)) +
                    0x1000u;                             /* 0x01311E, 0x013124 */
    uint16_t row = (uint16_t)(rd16(m, layer + 0x1Au) + 0x40u); /* 0x013128, 0x01312C */
    wr16(m, layer + 0x1Au, row);                          /* 0x013130 */
    r->a[3] = base + (((row + 0x140u) & 0x03F0u) >> 2);  /* 0x013134..0x01313E */
    r->a[2] = rd32(m, layer + 0x1Cu);                    /* 0x013140 */

    do {
        uint16_t command = rd16(m, r->a[2]);              /* 0x013144 */
        r->a[2] += 2u;
        if ((command & 0x80FFu) != 0x8000u)              /* 0x013146, 0x013186, 0x01318A */
            return -1;                                  /* 0x013148, 0x01318C (no capture reaches them yet, not counted) */
        int32_t row_offset = (int8_t)rd8(m, r->a[2]++);  /* 0x0131AA..0x0131B0 */
        int32_t col_offset = (int8_t)rd8(m, r->a[2]++);  /* 0x0131B2..0x0131BA */
        r->a[0] = r->a[3] + (uint32_t)(row_offset * 256 + col_offset * 4); /* 0x0131A8..0x0131BA */
        r->d[1] = rd8(m, r->a[2]++);                     /* 0x0131BC, 0x0131BE */
        r->d[0] = rd8(m, r->a[2]++);                     /* 0x0131C0, 0x0131C2 */
        push_long(m, r, 0x0131CAu);                      /* 0x0131C4 */
        clear_tile_rectangle(m, r);
    } while ((rd8(m, r->a[2]) & 0x40u) == 0u);           /* 0x0131CA, 0x0131CE */

    wr32(m, layer + 0x1Cu, r->a[2]);                     /* 0x0131D2 */
    r->a[7] += 4u;                                       /* 0x0131D6 */
    return 0;
}

int Gl_0191F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t layer = r->a[4];
    uint32_t scroll = r->a[5] - 0x7F58u;

    push_long(m, r, 0x0191F6u);                          /* 0x0191F0 */
    if (Gl_013000(m, r) < 0)
        return -1;
    wr16(m, layer + 0x16u, 0x0101u);                     /* 0x0191F6 */
    r->d[0] = 0u;                                        /* 0x0191FC */
    r->d[1] = set_word(r->d[1], 0u);                     /* 0x0191FE */
    r->a[0] = 0x019224u;                                 /* 0x019202 */
    push_long(m, r, 0x01920Au);                          /* 0x019206 */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr32(m, layer, 0x019210u);                           /* 0x01920A */

    /* ROM 0x019210: project the layer, advance scroll and run the tile script. */
    push_long(m, r, 0x019216u);                          /* 0x019210 */
    if (Gl_012B24(m, r) < 0)
        return -1;
    wr16(m, scroll, (uint16_t)(rd16(m, scroll) + 8u));    /* 0x019216 */
    push_long(m, r, 0x019222u);                          /* 0x01921C */
    if (update_initial_tiles(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                       /* 0x019222 */
    return 0;
}
