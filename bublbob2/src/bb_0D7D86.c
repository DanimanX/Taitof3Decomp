/* ROM 0x0D7D86: load horizontal speed from the actor speed class. */
#include "bb_auto.h"

int Bb_0D7D86(const f3mem_t *m, f3regs_t *r)
{
    uint16_t speed_class = rd16(m, r->a[6] + 0x4Cu);               /* 0x0D7D86 */
    r->d[0] = set_word(r->d[0], speed_class);
    r->d[5] = rd32(m, 0x01BCE0u + (uint32_t)((int16_t)speed_class * 4)); /* 0x0D7D8A */
    r->a[7] += 4u;                                                /* 0x0D7D92 */
    return 0;
}
