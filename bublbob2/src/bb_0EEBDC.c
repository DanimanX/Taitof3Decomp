/* ROM 0x0EEBDC: transpose an 8x8 packed 4-bit character in graphics RAM.
 * The sign of the selector at A6+0xC reverses the output column order. */
#include "bb_auto.h"

int Bb_0EEBDC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t scratch = 0x400738u;
    uint32_t selector = r->a[6] + 0xCu;
    uint16_t offset = (uint16_t)((uint32_t)rd16(m, selector) << 5);

    /* 0x0EEBDC saves D5-D7 and A1, which stay in local variables here. */
    r->a[0] = 0x61E000u + (uint32_t)(int32_t)(int16_t)offset;   /* 0x0EEBE0-0x0EEBEC */
    for (int row = 7; row >= 0; --row)                         /* 0x0EEBEE-0x0EEBFA */
        wr32(m, scratch + (unsigned)row * 4u, 0u);

    for (int row = 7; row >= 0; --row) {                       /* 0x0EEBFE / 0x0EEC32 */
        for (int column = 7; column >= 0; --column) {          /* 0x0EEC00 / 0x0EEC2E */
            uint32_t pixels = rd32(m, r->a[0] + (unsigned)row * 4u); /* 0x0EEC02 */
            uint32_t pixel = (pixels >> (4u * (unsigned)column)) & 0xFu; /* 0x0EEC06-0x0EEC0E */
            unsigned position = (rd16(m, selector) & 0x8000u) ? 7u - (unsigned)row : (unsigned)row; /* 0x0EEC14-0x0EEC20 */
            uint32_t destination = scratch + (unsigned)column * 4u;

            r->d[0] = pixel << (4u * position);               /* 0x0EEC22-0x0EEC28 */
            wr32(m, destination, rd32(m, destination) | r->d[0]); /* 0x0EEC2A */
        }
    }

    for (unsigned row = 0; row < 8u; ++row) {                  /* 0x0EEC36-0x0EEC3A */
        wr32(m, r->a[0], rd32(m, scratch + row * 4u));
        r->a[0] += 4u;
    }
    r->a[7] += 4u;                                            /* 0x0EEC3E-0x0EEC42 */
    return 0;
}
