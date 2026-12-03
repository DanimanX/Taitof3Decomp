/* ROM 0x0AC68E: increment the item's word at +0x10 and clear the item on carry. */
#include "bb_auto.h"

int Bb_0AC68E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t item = r->a[4];
    uint32_t sum = rd16(m, item + 0x10u) + 0x4040u;  /* 0x0AC68E */
    wr16(m, item + 0x10u, (uint16_t)sum);
    if (sum > 0xFFFFu)                              /* 0x0AC694 */
        wr32(m, item, 0u);                          /* 0x0AC696 */
    r->a[7] += 4u;                                 /* 0x0AC698 */
    return 0;
}
