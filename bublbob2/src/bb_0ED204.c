/* ROM 0x0ED204: enable one coin input when its credit count is below nine. */
#include "bb_auto.h"

int Bb_0ED204(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a2 = r->a[2];
    uint8_t mask = (uint8_t)(1u << (r->d[0] & 7u));
    uint8_t outputs = rd8(m, a2);

    if (rd8(m, a5 - 0x7D8Cu) || rd16(m, a5 - 0x7DE0u) >= 9u) /* 0x0ED204-0x0ED210 */
        wr8(m, a2, (uint8_t)(outputs & ~mask)); /* 0x0ED212-0x0ED214 */
    else
        wr8(m, a2, (uint8_t)(outputs | mask));  /* 0x0ED216 */
    r->a[7] += 4u;                            /* 0x0ED218 */
    return 0;
}
