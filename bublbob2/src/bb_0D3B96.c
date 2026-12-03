/* ROM 0x0D3B96: scan the block row in both directions when requested.
 * Request state 2 if fewer than five empty columns were traversed. */
#include "bb_auto.h"

/* ROM 0x002160: look up a cell in the 36-column map. The callee
 * restores D0/A0 and returns the byte as a word in its stack arguments. */
static uint16_t map_cell(const f3mem_t *m, uint32_t map, uint16_t row, uint16_t column)
{
    int16_t offset = (int16_t)(uint16_t)(row * 0x24u + column); /* 0x002168-0x002170 */

    return rd8(m, map + (uint32_t)(int32_t)offset);             /* 0x002174-0x00217C */
}

int Bb_0D3B96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint8_t flags = rd8(m, enemy + 0x6Eu);                      /* 0x0D3B9A-0x0D3BA0 */

    if (flags & 8u) {
        uint16_t first = (uint16_t)((rd16(m, enemy + 6u) >> 3) - 2u); /* 0x0D3BAC-0x0D3BB2 */
        uint16_t row = (uint16_t)((rd16(m, enemy + 0x0Au) >> 3) - 1u); /* 0x0D3BB6-0x0D3BBC */
        uint32_t map = r->a[5] - 0x0AD8u;                     /* 0x0D3BC4 */
        uint16_t count = 0u;                                   /* 0x0D3BAA */
        uint16_t column = first;

        wr8(m, enemy + 0x6Eu, flags & (uint8_t)~8u);           /* 0x0D3BA4 */
        while (map_cell(m, map, row, column) == 0u) {         /* 0x0D3BB4-0x0D3BD8 */
            column++;                                         /* 0x0D3BDA */
            count++;                                          /* 0x0D3BDC */
            if ((int16_t)column > 0x24)                       /* 0x0D3BDE-0x0D3BE4 */
                break;
        }
        column = first;                                       /* 0x0D3BE6-0x0D3BEC */
        while (map_cell(m, map, row, column) == 0u) {         /* 0x0D3BEE-0x0D3C12 */
            column--;                                         /* 0x0D3C14 */
            count++;                                          /* 0x0D3C16 */
            if (column & 0x8000u)                            /* 0x0D3C18-0x0D3C1C */
                break;
        }
        if ((int16_t)count < 5)                               /* 0x0D3C1E-0x0D3C22 */
            wr8(m, enemy + 0x63u, 2u);                        /* 0x0D3C24 */
    }
    r->a[7] += 4u;                                           /* 0x0D3C2A-0x0D3C2E */
    return 0;
}
