/* ROM 0x0D9DD0: load twice the indexed horizontal speed into d5. */
#include "bb_auto.h"

int Bb_0D9DD0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t index = rd16(m, r->a[6] + 0x4Cu); /* 0x0D9DD0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | index;
    r->d[5] = rd32(m, 0x0001BCE0u + (uint32_t)(int32_t)(int16_t)index * 4u); /* 0x0D9DD4 */
    r->d[5] <<= 1;                             /* 0x0D9DDC */
    r->a[7] += 4u;                             /* 0x0D9DDE */
    return 0;
}
