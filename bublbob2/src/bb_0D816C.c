/* ROM 0x0D816C: initialize the attack delay and animation and face the target. */
#include "bb_auto.h"

int Bb_0D816C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t actor = r->a[6];
    wr8(m, actor + 0x6Fu, 0x60u);                                 /* 0x0D816C */
    wr32(m, actor + 0x26u, 0x0D7B60u);                            /* 0x0D8172 */
    wr32(m, actor + 0x2Au, rd32(m, actor + 0x26u));                /* 0x0D817A */
    wr16(m, actor + 0x2Eu, 0u);                                   /* 0x0D8180 */
    r->a[0] = rd32(m, actor + 0x7Cu);                              /* 0x0D8184 */
    uint16_t dx = (uint16_t)(rd16(m, actor + 6u) -
                              rd16(m, r->a[0] + 6u));              /* 0x0D8188-0x0D818C */
    r->d[0] = set_word(r->d[0], dx);
    wr8(m, actor + 0x66u, (dx & 0x8000u) ? 0u : 1u);              /* 0x0D8190-0x0D8198 */
    wr8(m, actor + 0x6Eu, (uint8_t)(rd8(m, actor + 0x6Eu) + 1u)); /* 0x0D819E */
    r->a[7] += 4u;                                                 /* 0x0D81A2 */
    return 0;
}
