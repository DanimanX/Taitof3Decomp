/* ROM 0x0DDCE8: initialize the boss's final movement toward the target player. */
#include "bb_auto.h"

int Bb_0DDCE8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t boss = r->a[6];
    wr8(m, boss, rd8(m, boss) | 4u); /* 0x0DDCE8 */
    r->a[0] = rd32(m, boss + 0x7Cu); /* 0x0DDCEC */
    wr32(m, boss + 0x68u, 0x10000u); /* 0x0DDCF0 */
    wr32(m, boss + 0x6Cu, 0x30000u); /* 0x0DDCF8 */
    uint16_t target_x = rd16(m, r->a[0] + 6u); /* 0x0DDD00 */
    r->d[0] = set_word(r->d[0], target_x);
    if (target_x < rd16(m, boss + 6u)) /* 0x0DDD04–0x0DDD08 unsigned compare */
        wr32(m, boss + 0x68u, 0u - rd32(m, boss + 0x68u)); /* 0x0DDD0A */
    wr8(m, boss + 0x70u, rd8(m, boss + 0x70u) + 1u); /* 0x0DDD0E */
    r->a[7] += 4u; /* 0x0DDD12 */
    return 0;
}
