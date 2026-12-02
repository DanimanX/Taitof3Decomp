/* ROM 0x0C0E58: scan the nearby block-map row and choose the next state */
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

int Bb_0C0E58(const f3mem_t *m, f3regs_t *r)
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
