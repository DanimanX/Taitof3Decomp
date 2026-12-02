/* ROM 0x0C0AB4: walk along a platform and test whether the player is in attack range */
#include "bb_auto.h"

static uint32_t low_word(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* ROM 0x002160: read one cell from the 36-column block map. */
static uint8_t map_cell(const f3mem_t *m, uint32_t a5, uint16_t row, uint16_t col)
{
    /* 0x002164-0x00217C: word index, sign-extended for the byte load. */
    int16_t index = (int16_t)(row * 36u + col);
    return rd8(m, a5 - 0xAD8u + (uint32_t)(int32_t)index);
}

/* ROM 0x0C0E58: scan the row around the enemy */
static int h_0C0E58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    if (rd8(m, enemy + 0x68u) & 2u) {                  /* 0x0C0E5C-0x0C0E62 */
        wr8(m, enemy + 0x68u, rd8(m, enemy + 0x68u) & ~2u); /* 0x0C0E66 */
        uint16_t col = (rd16(m, enemy + 6u) >> 3) - 2u;    /* 0x0C0E6E-0x0C0E74 */
        uint16_t row = (rd16(m, enemy + 0xAu) >> 3) - 1u;  /* 0x0C0E78-0x0C0E7E */
        uint16_t count = 0;                            /* 0x0C0E6C */
        uint16_t scan = col;
        do {                                          /* 0x0C0E76-0x0C0E98 */
            if (map_cell(m, r->a[5], row, scan))
                break;
            ++scan;
            ++count;                                  /* 0x0C0E9C-0x0C0EA6 */
        } while ((int16_t)scan <= 0x24);
        scan = col;                                   /* 0x0C0EA8-0x0C0EAE */
        do {                                          /* 0x0C0EB0-0x0C0ED2 */
            if (map_cell(m, r->a[5], row, scan))
                break;
            --scan;
            ++count;                                  /* 0x0C0ED6-0x0C0EDE */
        } while ((int16_t)scan >= 0);
        if ((int16_t)count < 5)                       /* 0x0C0EE0-0x0C0EE6 */
            wr8(m, enemy + 0x61u, 1);
    }
    r->a[7] += 4u;                                    /* 0x0C0EEC-0x0C0EF0 */
    return 0;
}

/* ROM 0x0C0B52: choose an attack based on the player's position */
static int h_0C0B52(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6], player = r->a[0];
    uint16_t dy = rd16(m, enemy + 0xAu) - rd16(m, player + 0xAu); /* 0x0C0B52-0x0C0B56 */
    if (dy & 0x8000u)
        dy = (uint16_t)-dy;                            /* 0x0C0B5A-0x0C0B5C */
    r->d[1] = low_word(r->d[1], dy);
    if (dy <= 0x20u) {                                 /* 0x0C0B5E-0x0C0B62 */
        int16_t dx = (int16_t)(rd16(m, enemy + 6u) - rd16(m, player + 6u)); /* 0x0C0B64-0x0C0B68 */
        r->d[2] = low_word(r->d[2], (uint16_t)dx);
        if (rd8(m, enemy + 0x60u) ? (dx >= 0 && dx <= 0x78) : (dx < 0 && dx >= -0x78)) {
            /* 0x0C0B6C-0x0C0B9C */
            if (dy) {
                wr8(m, enemy + 0x61u, 1);              /* 0x0C0B80 / 0x0C0B96 */
            } else if (!(rd8(m, enemy + 0x68u) & 4u)) { /* 0x0C0B9E-0x0C0BA4 */
                wr8(m, enemy + 0x61u, 2);              /* 0x0C0BA6 */
                wr8(m, enemy + 0x6Bu, 1);              /* 0x0C0BAC */
            }
        }
    }
    r->a[7] += 4u;                                    /* 0x0C0B86 / 0x0C0B9C / 0x0C0BB2 */
    return 0;
}

int Bb_0C0AB4(const f3mem_t *m, f3regs_t *r)
{

    uint32_t enemy = r->a[6];
    push_long(m, r, 0x0C0AB8u);                        /* 0x0C0AB4 */
    h_0C0E58(m, r);
    wr8(m, enemy + 0x6Bu, 0);                         /* 0x0C0AB8 */
    int left = rd8(m, enemy + 0x60u) != 0;             /* 0x0C0ABC-0x0C0AC0 */
    uint32_t x = rd32(m, enemy + 6u);
    wr32(m, enemy + 6u, left ? x - r->d[0] : x + r->d[0]); /* 0x0C0AC2 / 0x0C0B0C */
    if (!(rd8(m, enemy + 1u) & (left ? 8u : 4u))) {     /* 0x0C0AC6 / 0x0C0B10 */
        uint16_t row = (rd16(m, enemy + 0xAu) >> 3) - 1u;
        r->d[3] = low_word(r->d[3], row);              /* 0x0C0ACE-0x0C0AD4 / 0x0C0B18-0x0C0B1E */
        r->d[2] = 1;                                  /* 0x0C0AD6 / 0x0C0B20 */
        do {
            uint16_t col = (rd16(m, enemy + 6u) >> 3) - 2u;
            col += left ? -(uint16_t)r->d[2] : (uint16_t)r->d[2]; /* 0x0C0AD8-0x0C0AE0 / 0x0C0B22-0x0C0B2A */
            r->d[1] = low_word(r->d[1], map_cell(m, r->a[5], row, col)); /* 0x0C0AE2-0x0C0AFC / 0x0C0B2C-0x0C0B46 */
            if (!(uint16_t)r->d[1])
                return h_0C0B52(m, r);                 /* 0x0C0AFE / 0x0C0B48 */
            r->d[2] = low_word(r->d[2], (uint16_t)(r->d[2] - 1u)); /* 0x0C0B00 / 0x0C0B4A */
        } while ((uint16_t)r->d[2] != 0xFFFFu);
    }
    wr8(m, enemy + 0x60u, left ? 0u : 1u);             /* 0x0C0B04-0x0C0B0A / 0x0C0B4E */
    return h_0C0B52(m, r);
}
