/* ROM 0x0C0BDC: select the walking behavior by relative height */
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

/* ROM 0x0C0C00: walk and count blocked turns */
static int h_0C0C00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    int left = rd8(m, enemy + 0x60u) != 0;             /* 0x0C0C00-0x0C0C04 */
    uint32_t x = rd32(m, enemy + 6u);
    wr32(m, enemy + 6u, left ? x - r->d[0] : x + r->d[0]); /* 0x0C0C06 / 0x0C0C1E */
    if (rd8(m, enemy + 1u) & (left ? 8u : 4u)) {       /* 0x0C0C0A / 0x0C0C22 */
        wr8(m, enemy + 0x65u, rd8(m, enemy + 0x65u) + 1u); /* 0x0C0C12 / 0x0C0C2A */
        wr8(m, enemy + 0x60u, left ? 0u : 1u);         /* 0x0C0C16 / 0x0C0C2E */
        if (!left) {                                 /* 0x0C0C1C */
            r->a[7] += 4u;
            return 0;
        }
    }
    if ((int8_t)rd8(m, enemy + 0x65u) > 5) {     /* 0x0C0C32-0x0C0C38 */
        uint8_t timer = rd8(m, enemy + 0x6Du) - 1u;     /* 0x0C0C3A */
        wr8(m, enemy + 0x6Du, timer);
        if (timer & 0x80u) {                          /* 0x0C0C3E */
            wr8(m, enemy + 0x68u, rd8(m, enemy + 0x68u) | 1u); /* 0x0C0C40 */
            wr8(m, enemy + 0x6Du, 0x7F);              /* 0x0C0C46 */
        }
    }
    r->a[7] += 4u;                                   /* 0x0C0C1C / 0x0C0C4C */
    return 0;
}

/* ROM 0x0C0C4E: walk and search for a route upward */
static int h_0C0C4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    int left = rd8(m, enemy + 0x60u) != 0;             /* 0x0C0C4E-0x0C0C52 */
    uint32_t x = rd32(m, enemy + 6u);
    wr32(m, enemy + 6u, left ? x - r->d[0] : x + r->d[0]); /* 0x0C0C54 / 0x0C0C6C */
    if (rd8(m, enemy + 1u) & (left ? 8u : 4u)) {       /* 0x0C0C58 / 0x0C0C70 */
        wr8(m, enemy + 0x60u, left ? 0u : 1u);         /* 0x0C0C60 / 0x0C0C78 */
        wr8(m, enemy + 0x65u, rd8(m, enemy + 0x65u) + 1u); /* 0x0C0C66 / 0x0C0C7C */
    }
    uint16_t y = rd16(m, enemy + 0xAu);
    if ((int16_t)y > 0x38) {                          /* 0x0C0C80-0x0C0C86 */
        uint16_t col = (rd16(m, enemy + 6u) >> 3) - 2u; /* 0x0C0C8A-0x0C0C90 */
        r->d[1] = low_word(r->d[1], col);
        r->d[2] = low_word(r->d[2], 4);               /* 0x0C0C92 */
        do {
            uint16_t row = (y >> 3) - (uint16_t)r->d[2] - 2u; /* 0x0C0C96-0x0C0CA2 */
            uint8_t cell = map_cell(m, r->a[5], row, col); /* 0x0C0CA4-0x0C0CB6 */
            r->d[0] = low_word(r->d[0], cell);
            if (!cell) {                             /* 0x0C0CBA-0x0C0CBC */
                uint8_t timer = rd8(m, enemy + 0x6Du) - 1u; /* 0x0C0CC6 */
                wr8(m, enemy + 0x6Du, timer);
                if ((timer & 0x80u) || (int8_t)rd8(m, enemy + 0x65u) > 10) {
                    /* 0x0C0CCA-0x0C0CD2 / 0x0C0CD8-0x0C0CE6 */
                    wr8(m, enemy + 0x68u, rd8(m, enemy + 0x68u) | 1u);
                    wr8(m, enemy + 0x6Du, 0x7F);
                }
                break;
            }
            r->d[2] = low_word(r->d[2], (uint16_t)(r->d[2] - 1u)); /* 0x0C0CBE */
        } while ((uint16_t)r->d[2] != 0xFFFFu);
    }
    r->a[7] += 4u;                                   /* 0x0C0CEC */
    return 0;
}

int Bb_0C0BDC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint16_t y = rd16(m, enemy + 0xAu);
    if (rd16(m, enemy + 0x66u) != y)                  /* 0x0C0BDC-0x0C0BE4 */
        wr8(m, enemy + 0x65u, 0);                     /* 0x0C0BE6 */
    r->d[1] = low_word(r->d[1], y);                   /* 0x0C0BEA */
    if (y <= rd16(m, r->a[0] + 0xAu)) {              /* 0x0C0BEE-0x0C0BF2 */
        push_long(m, r, 0x0C0BF8u);                   /* 0x0C0BF4 */
        h_0C0C00(m, r);
    } else {
        push_long(m, r, 0x0C0BFEu);                   /* 0x0C0BFA */
        h_0C0C4E(m, r);
    }
    r->a[7] += 4u;                                   /* 0x0C0BF8 / 0x0C0BFE */
    return 0;
}
