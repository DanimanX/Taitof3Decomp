/* ROM 0x0C64BE: flash the stationary effect until its timer starts the ending animation. */
#include "bb_auto.h"

static void animate(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, r->a[6]);
    push_long(m, r, ret);
    Bb_0431AE(m, r);
    r->a[7] += 4u;
}

int Bb_0C64BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x0101u); /* 0x0C64BE */
    uint32_t effect = r->a[6];

    uint32_t parent = r->a[0] = rd32(m, effect + 0x30u); /* 0x0C64C2 */
    wr8(m, effect + 0xEu, rd8(m, parent + 0x5Eu)); /* 0x0C64C6 */
    uint8_t phase = (uint8_t)(rd8(m, effect + 0x26u) ^ 1u);
    wr8(m, effect + 0x26u, phase); /* 0x0C64CC */
    if (phase) /* 0x0C64D2–0x0C64D8 */
        wr8(m, effect + 0xEu, 0xB2u);

    uint16_t timer = (uint16_t)(rd16(m, effect + 0x24u) - 1u);
    wr16(m, effect + 0x24u, timer); /* 0x0C64DE */
    if (timer & 0x8000u) { /* 0x0C64E2 */
        wr32(m, r->a[4], 0x0C651Cu); /* 0x0C64E4 */
        wr8(m, effect + 0xEu, 0u); /* 0x0C64EA */
        wr16(m, effect + 0xAu, rd16(m, effect + 0xAu) + 8u); /* 0x0C64EE */
        wr32(m, effect + 0x38u, 0x0C3424u); /* 0x0C64F2 */
        wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C64FA */
        wr16(m, effect + 0x3Cu, 0u); /* 0x0C6500 */
        wr8(m, effect + 0x2u, rd8(m, effect + 0x2u) & ~0x80u); /* 0x0C6504 */
        animate(m, r, 0x0C6512u); /* 0x0C650A–0x0C6512 */
    }
    /* 0x0C6516 restore saved registers and return. */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;
    return 0;
}
