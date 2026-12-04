/* ROM 0x0DDAB8: aim the boss toward (0xA0, 0x70), prepare its movement and restore scroll. */
#include "bb_auto.h"

int Bb_0DDAB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t boss = r->a[6], globals = r->a[5];
    wr8(m, boss, rd8(m, boss) | 4u); /* 0x0DDAB8 */
    r->d[0] = 0u; /* 0x0DDABC */
    push_long(m, r, 0xA00000u); /* 0x0DDABE */
    push_long(m, r, 0x700000u); /* 0x0DDAC4 */
    push_long(m, r, rd32(m, boss + 6u)); /* 0x0DDACA */
    push_long(m, r, rd32(m, boss + 0xAu)); /* 0x0DDACE */
    push_word(m, r, 0u); /* 0x0DDAD2 */
    push_long(m, r, 0u); /* 0x0DDAD6 */
    push_long(m, r, 0x0DDAE2u); /* 0x0DDADC */
    if (Bb_0BDC16(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 4u)); /* 0x0DDAE2 */
    r->a[7] += 0x16u; /* 0x0DDAE6 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] >> 8); /* 0x0DDAEA–0x0DDAEC */
    push_word(m, r, (uint16_t)r->d[0]); /* 0x0DDAF0 */
    push_word(m, r, 0x20u); /* 0x0DDAF2 */
    push_long(m, r, 0u); /* 0x0DDAF6 */
    push_long(m, r, 0u); /* 0x0DDAFC */
    push_long(m, r, 0x0DDB08u); /* 0x0DDB02 */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    wr32(m, boss + 0x68u, rd32(m, r->a[7] + 4u)); /* 0x0DDB08 */
    wr32(m, boss + 0x6Cu, rd32(m, r->a[7])); /* 0x0DDB0E */
    r->a[7] += 0xCu; /* 0x0DDB12 */
    wr8(m, boss + 0x70u, rd8(m, boss + 0x70u) + 1u); /* 0x0DDB16 */
    wr32(m, boss + 0x26u, 0x0DC668u); /* 0x0DDB1A */
    wr32(m, boss + 0x2Au, 0x0DC668u); /* 0x0DDB22 */
    wr16(m, boss + 0x2Eu, 0u); /* 0x0DDB2A */
    wr16(m, globals - 0x7D60u, rd16(m, globals + 0x6F40u)); /* 0x0DDB2E */
    r->a[7] += 4u; /* 0x0DDB34 */
    return 0;
}
