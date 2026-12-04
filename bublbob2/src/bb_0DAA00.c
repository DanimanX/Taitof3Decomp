/* ROM 0x0DAA00: load the horizontal speed indexed by the enemy speed class. */
#include "bb_auto.h"

int Bb_0DAA00(const f3mem_t *m, f3regs_t *r)
{
    uint16_t speed = rd16(m, r->a[6] + 0x4Cu);

    r->d[0] = set_word(r->d[0], speed);               /* 0x0DAA00 */
    r->d[5] = rd32(m, 0x01BCE0u + (uint32_t)(int32_t)(int16_t)speed * 4u); /* 0x0DAA04 */
    r->a[7] += 4u;                                    /* 0x0DAA0C */
    return 0;
}
