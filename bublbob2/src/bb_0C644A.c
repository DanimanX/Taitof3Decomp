/* ROM 0x0C644A: flash the falling effect and choose its next state on collision or timer expiry. */
#include "bb_auto.h"

static void animate(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, r->a[6]);
    push_long(m, r, ret);
    Bb_0431AE(m, r);
    r->a[7] += 4u;
}

int Bb_0C644A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x0101u); /* 0x0C644A */
    uint32_t effect = r->a[6];

    uint32_t parent = r->a[0] = rd32(m, effect + 0x30u); /* 0x0C644E */
    wr8(m, effect + 0xEu, rd8(m, parent + 0x5Eu)); /* 0x0C6452 */
    uint8_t phase = (uint8_t)(rd8(m, effect + 0x26u) ^ 1u);
    wr8(m, effect + 0x26u, phase); /* 0x0C6458 */
    if (phase) /* 0x0C645E–0x0C6464 */
        wr8(m, effect + 0xEu, 0xB2u);

    if (rd8(m, effect + 1u) & 1u) { /* 0x0C646A–0x0C6470 */
        wr32(m, r->a[4], 0x0C6436u); /* 0x0C6472–0x0C6478 */
    } else {
        r->d[0] = rd32(m, effect + 0x28u); /* 0x0C647A */
        wr32(m, effect + 0xAu, rd32(m, effect + 0xAu) + r->d[0]); /* 0x0C647E */
        uint16_t timer = (uint16_t)(rd16(m, effect + 0x24u) - 1u);
        wr16(m, effect + 0x24u, timer); /* 0x0C6482 */
        if (timer & 0x8000u) { /* 0x0C6486 */
            wr8(m, effect + 0x0u, rd8(m, effect + 0x0u) | 0x04u); /* 0x0C6488 */
            wr32(m, r->a[4], 0x0C651Cu); /* 0x0C648C */
            wr8(m, effect + 0xEu, 0u); /* 0x0C6492 */
            wr16(m, effect + 0xAu, rd16(m, effect + 0xAu) + 8u); /* 0x0C6496 */
            wr32(m, effect + 0x38u, 0x0C3424u); /* 0x0C649A */
            wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C64A2 */
            wr16(m, effect + 0x3Cu, 0u); /* 0x0C64A8 */
        }
        animate(m, r, 0x0C64B4u); /* 0x0C64AC–0x0C64B4 */
    }
    /* 0x0C64B8 restore saved registers and return. */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;
    return 0;
}
