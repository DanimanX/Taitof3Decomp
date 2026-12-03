/* ROM 0x0C0D7E: restart the animation and advance the enemy's state. */
#include "bb_auto.h"

int Bb_0C0D7E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    wr32(m, enemy + 0x26u, 0x0C0840u);               /* 0x0C0D7E */
    wr32(m, enemy + 0x2Au, 0x0C0840u);               /* 0x0C0D86 */
    wr16(m, enemy + 0x2Eu, 0u);                       /* 0x0C0D8E */
    wr8(m, enemy + 0x6Bu, rd8(m, enemy + 0x6Bu) + 1u); /* 0x0C0D92 */
    r->a[7] += 4u;                                   /* 0x0C0D96 */
    return 0;
}
