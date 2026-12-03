/* ROM 0x0ABE96: item A4 enters state 0x44: raise y by 0x10, set display bits
 * (+1 bit 7, +2 bit 6, +3 bit 6), tile 0x0E0A, clear +0x2C, vy = -6.0
 * (0xFFFA0000). */
#include "bb_auto.h"

int Bb_0ABE96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x0Au, (uint16_t)(rd16(m, a4 + 0x0Au) - 0x0010u)); /* 0x0ABE96 */
    wr8(m, a4 + 1u, (uint8_t)(rd8(m, a4 + 1u) | 0x80u)); /* 0x0ABE9C */
    wr8(m, a4 + 2u, (uint8_t)(rd8(m, a4 + 2u) | 0x40u)); /* 0x0ABEA2 */
    wr8(m, a4 + 3u, (uint8_t)(rd8(m, a4 + 3u) | 0x40u)); /* 0x0ABEA8 */
    wr16(m, a4 + 4u, 0x0E0Au);                 /* 0x0ABEAE */
    wr8(m, a4 + 0x24u, 0x44u);                 /* 0x0ABEB4 */
    wr32(m, a4 + 0x2Cu, 0u);                   /* 0x0ABEBA */
    wr32(m, a4 + 0x28u, 0xFFFA0000u);          /* 0x0ABEBE */
    r->a[7] += 4u;                             /* 0x0ABEC6 rts */
    return 0;
}
