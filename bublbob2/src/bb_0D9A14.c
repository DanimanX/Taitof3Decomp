#include "bb_auto.h"

/* ROM 0x0D9A14: load horizontal speed from the enemy's speed index. */
int Bb_0D9A14(const f3mem_t *m, f3regs_t *r)
{
    uint16_t index = rd16(m, r->a[6] + 0x4Cu);       /* 0x0D9A14 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | index;
    r->d[5] = rd32(m, 0x01BCE0u + 4u * (uint32_t)(int32_t)(int16_t)index); /* 0x0D9A18 */
    r->a[7] += 4u;                                   /* 0x0D9A20 */
    return 0;
}
