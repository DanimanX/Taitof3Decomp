/* ROM 0x0DA27C: load the enemy's horizontal speed from its speed index. */
#include "bb_auto.h"

int Bb_0DA27C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t index = rd16(m, r->a[6] + 0x4Cu); /* 0x0DA27C */
    r->d[0] = set_word(r->d[0], index);
    r->d[5] = rd32(m, 0x0001BCE0u + (uint32_t)((int32_t)(int16_t)index * 4)); /* 0x0DA280 */
    r->a[7] += 4u;                             /* 0x0DA288 */
    return 0;
}
