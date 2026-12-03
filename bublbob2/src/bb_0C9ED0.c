/* ROM 0x0C9ED0: load the horizontal speed selected by the enemy's index. */
#include "bb_auto.h"

int Bb_0C9ED0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t index = rd16(m, r->a[6] + 0x4Cu);                 /* 0x0C9ED0 */
    r->d[0] = set_word(r->d[0], index);
    r->d[5] = rd32(m, 0x0001BCE0u + (uint32_t)((int16_t)index * 4)); /* 0x0C9ED4 */
    r->a[7] += 4u;                                            /* 0x0C9EDC rts */
    return 0;
}
