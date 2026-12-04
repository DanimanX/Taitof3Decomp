/* ROM 0x0DBC02: release the enemy script on timeout and reset its animation state. */
#include "bb_auto.h"

int Bb_0DBC02(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint16_t timer = (uint16_t)(rd16(m, enemy + 0x6Au) - 1u);

    wr8(m, enemy + 2u, rd8(m, enemy + 2u) | 0x10u); /* 0x0DBC02 */
    wr16(m, enemy + 0x6Au, timer);                 /* 0x0DBC08 */
    if (timer & 0x8000u) {                         /* 0x0DBC0C */
        wr16(m, enemy + 0x6Au, 0x1Eu);             /* 0x0DBC0E */
        wr8(m, enemy + 2u, rd8(m, enemy + 2u) & ~0x10u); /* 0x0DBC14 */
        wr32(m, enemy + 0x26u, 0x0DB818u);         /* 0x0DBC1A */
        wr32(m, enemy + 0x2Au, rd32(m, enemy + 0x26u)); /* 0x0DBC22 */
        wr16(m, enemy + 0x2Eu, 0);                 /* 0x0DBC28 */
        wr8(m, enemy + 0x61u, 0);                  /* 0x0DBC2C */
        wr8(m, enemy + 0x6Cu, 0);                  /* 0x0DBC32 */
    }
    r->a[7] += 4u;                                /* 0x0DBC36 */
    return 0;
}
