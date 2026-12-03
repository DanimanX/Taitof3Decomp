/* ROM 0x0D62F2: load the enemy's horizontal speed from its type. */
#include "bb_auto.h"

int Bb_0D62F2(const f3mem_t *m, f3regs_t *r)
{
    uint16_t type = rd16(m, r->a[6] + 0x4Cu); /* 0x0D62F2 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | type;
    r->d[5] = rd32(m, 0x01BCE0u + (uint32_t)((int16_t)type * 4)); /* 0x0D62F6 */
    r->a[7] += 4u; /* 0x0D62FE */
    return 0;
}
