/* ROM 0x013E24: Initialize scroll layer parameters and run the first update. */
#include "gl_auto.h"

/* ROM 0x0024A4: Clear a rectangle of longs in the tilemap. */
static void clear_tiles(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, (uint16_t)r->d[2]);                    /* 0x0024A4 */
    r->d[2] = 0;                                          /* 0x0024A6 */
    unsigned rows = (uint16_t)r->d[1] + 1u;
    unsigned columns = (uint16_t)r->d[0] + 1u;
    for (unsigned row = 0; row < rows; ++row) {           /* 0x0024A8..0x0024BA */
        r->a[1] = r->a[0];                                /* 0x0024AC */
        for (unsigned col = 0; col < columns; ++col) {   /* 0x0024B0 */
            wr32(m, r->a[1], 0);                          /* 0x0024AE */
            r->a[1] += 4u;
        }
        r->a[0] += 0x100u;                                /* 0x0024B4 */
    }
    r->d[1] = 0xFFFFFFFFu;                               /* 0x0024B0, 0x0024B8..0x0024BA */
    r->d[2] = rd16(m, r->a[7]);                           /* 0x0024BE */
    r->a[7] += 6u;                                        /* 0x0024BE..0x0024C0 */
}

/* ROM 0x01310A: Advance the tilemap stream when a new column is visible. */
static int update_tiles(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t column = rd16(m, a4 + 0x1Au);
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x18u));     /* 0x01310A */
    r->d[0] = set_word(r->d[0], r->d[0] - column);         /* 0x01310E */
    if ((int16_t)r->d[0] < 0x40) {                        /* 0x013112..0x013116 */
        /* 0x013118 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 4u));         /* 0x01311A */
    uint32_t index = (uint32_t)((int16_t)r->d[0] * 4);
    r->a[3] = rd32(m, 0x0131D8u + index) + 0x1000u;       /* 0x01311E..0x013124 */
    column += 0x40u;                                      /* 0x013128..0x01312C */
    wr16(m, a4 + 0x1Au, column);                          /* 0x013130 */
    uint16_t offset = (uint16_t)(((column + 0x140u) & 0x3F0u) >> 2);
    r->d[0] = set_word(r->d[0], offset);                   /* 0x013134..0x01313C */
    r->a[3] += offset;                                    /* 0x01313E */
    r->a[2] = rd32(m, a4 + 0x1Cu);                        /* 0x013140 */
    uint16_t command = rd16(m, r->a[2]);                  /* 0x013144 */
    r->a[2] += 2u;
    r->d[0] = set_word(r->d[0], command);
    if ((command & 0x80FFu) != 0x8000u)                   /* 0x013146, 0x013186..0x01318C */
        /* 0x013148, 0x01318E (no capture reaches them yet, not counted) */
        return -1;

    r->a[0] = r->a[3];                                    /* 0x0131A8 */
    int32_t row = (int8_t)rd8(m, r->a[2]++);               /* 0x0131AA..0x0131AE */
    r->a[0] += (uint32_t)(row * 0x100);                   /* 0x0131B0 */
    int32_t col = (int8_t)rd8(m, r->a[2]++);               /* 0x0131B2..0x0131B8 */
    r->a[0] += (uint32_t)(col * 4);                       /* 0x0131BA */
    r->d[1] = rd8(m, r->a[2]++);                          /* 0x0131BC..0x0131BE */
    r->d[0] = rd8(m, r->a[2]++);                          /* 0x0131C0..0x0131C2 */
    push_long(m, r, 0x0131CAu);                           /* 0x0131C4 */
    clear_tiles(m, r);
    if ((rd8(m, r->a[2]) & 0x40u) == 0u)                  /* 0x0131CA..0x0131CE */
        /* 0x013144 loop back (no capture reaches it yet, not counted) */
        return -1;
    wr32(m, a4 + 0x1Cu, r->a[2]);                         /* 0x0131D2 */
    r->a[7] += 4u;                                        /* 0x0131D6 */
    return 0;
}

/* ROM 0x013E46: Update parallax and scroll the tilemap. */
static int update_layer(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t scroll = r->a[5] - 0x7F3Cu;
    push_long(m, r, 0x013E4Au);                           /* 0x013E46 */
    if (Gl_012D4C(m, r) < 0)
        return -1;
    wr16(m, scroll, rd16(m, scroll) - 0x20u);             /* 0x013E4A */
    wr16(m, a4 + 0x34u, rd16(m, a4 + 0x34u) - 0x20u);   /* 0x013E50 */
    push_long(m, r, 0x013E5Au);                           /* 0x013E56 */
    if (update_tiles(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                        /* 0x013E5A */
    return 0;
}

int Gl_013E24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    wr16(m, a4 + 0x16u, 0x0203u);                        /* 0x013E24 */
    r->d[0] = 0x8000u;                                    /* 0x013E2A */
    r->d[1] = set_word(r->d[1], 0x5556u);                 /* 0x013E30 */
    r->a[0] = 0x013E5Cu;                                  /* 0x013E34 */
    push_long(m, r, 0x013E3Cu);                           /* 0x013E38 */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr8(m, a4 + 0x30u, 0xFFu);                           /* 0x013E3C */
    wr32(m, a4, 0x013E46u);                               /* 0x013E40 */
    return update_layer(m, r);                           /* 0x013E46 fall-through */
}
