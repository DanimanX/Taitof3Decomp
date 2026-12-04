#include "bb_auto.h"

/* ROM 0x0D9AF8: undo horizontal movement at a wall and reverse direction. */
int Bb_0D9AF8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t walls = rd8(m, a6 + 1u);                 /* 0x0D9AF8, 0x0D9B10 */
    if (walls & 4u)                                  /* 0x0D9AFE */
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) - r->d[5]); /* 0x0D9B00 */
    else if (walls & 8u)                             /* 0x0D9B16 */
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) + r->d[5]); /* 0x0D9B18 */
    if (walls & 0xCu) {
        wr8(m, a6 + 0x66u, rd8(m, a6 + 0x66u) ^ 1u); /* 0x0D9B04, 0x0D9B1C */
        wr8(m, a6 + 0x6Au, (uint8_t)(rd8(m, a6 + 0x6Au) + 1u)); /* 0x0D9B0A, 0x0D9B22 */
    }
    r->a[7] += 4u;                                   /* 0x0D9B0E, 0x0D9B26 */
    return 0;
}
