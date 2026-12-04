/* ROM 0x0DAAD8: undo horizontal movement at a wall, reverse direction
 * and count the turn. */
#include "bb_auto.h"

int Bb_0DAAD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    uint8_t collision = rd8(m, obj + 1u); /* 0x0DAAD8 / 0x0DAAF0 */
    uint32_t x = rd32(m, obj + 6u);

    if (collision & 4u) { /* 0x0DAADE-0x0DAAE0 */
        wr32(m, obj + 6u, x - r->d[5]);
    } else if (collision & 8u) { /* 0x0DAAF6-0x0DAAF8 */
        wr32(m, obj + 6u, x + r->d[5]);
    } else {
        r->a[7] += 4u; /* 0x0DAB06 */
        return 0;
    }
    wr8(m, obj + 0x66u, rd8(m, obj + 0x66u) ^ 1u); /* 0x0DAAE4 / 0x0DAAFC */
    wr8(m, obj + 0x6Au, (uint8_t)(rd8(m, obj + 0x6Au) + 1u)); /* 0x0DAAEA / 0x0DAB02 */
    r->a[7] += 4u; /* 0x0DAAEE / 0x0DAB06 */
    return 0;
}
