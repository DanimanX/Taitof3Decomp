/* ROM 0x0DD786: select the initial attack animation and advance the attack state. */
#include "bb_auto.h"
int Bb_0DD786(const f3mem_t *m, f3regs_t *r)
{
    uint32_t boss = r->a[6];
    wr32(m, boss + 0x26u, 0x0DC674u); /* 0x0DD786 */
    wr32(m, boss + 0x2Au, 0x0DC674u); /* 0x0DD78E */
    wr16(m, boss + 0x2Eu, 0u); /* 0x0DD794 */
    wr8(m, boss + 0x74u, rd8(m, boss + 0x74u) + 1u); /* 0x0DD798 */
    r->a[7] += 4u; /* 0x0DD79C */
    return 0;
}
