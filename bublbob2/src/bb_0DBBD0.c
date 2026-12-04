/* ROM 0x0DBBD0: advance the movement phase on floor contact,
 * otherwise apply the vertical displacement in D5. */
#include "bb_auto.h"

int Bb_0DBBD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];

    if (rd8(m, obj + 2u) & 2u) { /* 0x0DBBD0-0x0DBBD6 */
        wr8(m, obj + 0x6Cu, (uint8_t)(rd8(m, obj + 0x6Cu) + 1u)); /* 0x0DBBD8-0x0DBBDC */
    } else {
        wr32(m, obj + 0xAu, rd32(m, obj + 0xAu) + r->d[5]); /* 0x0DBBDE */
    }
    r->a[7] += 4u; /* 0x0DBBE2 */
    return 0;
}
