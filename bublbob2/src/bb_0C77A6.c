/* ROM 0x0C77A6: move the effect horizontally until collision or the screen edge, while tracking its parent. */
#include "bb_auto.h"

static void animate(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, r->a[6]);
    push_long(m, r, ret);
    Bb_0431AE(m, r);
    r->a[7] += 4u;
}

int Bb_0C77A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x0100u); /* 0x0C77A6 */
    uint32_t effect = r->a[6];

    uint32_t parent = r->a[0] = rd32(m, effect + 0x30u); /* 0x0C77AA */
    int16_t x = (int16_t)rd16(m, effect + 6u);
    if ((rd8(m, effect + 1u) & 2u) || x < 0 || x > 0x140) { /* 0x0C77AE–0x0C77C2 */
        wr32(m, r->a[4], 0x0C77FCu); /* 0x0C77C4 */
        wr8(m, effect + 0x1u, rd8(m, effect + 0x1u) | 0x80u); /* 0x0C77CA–0x0C77D0 */
    } else {
        r->d[0] = rd32(m, effect + 0x2Cu); /* 0x0C77D2 */
        wr32(m, effect + 6u, rd32(m, effect + 6u) + r->d[0]); /* 0x0C77D6 */
        animate(m, r, 0x0C77E2u); /* 0x0C77DA–0x0C77E2 */
    }
    wr8(m, effect + 0xEu, rd8(m, parent + 0xEu)); /* 0x0C77E6 */
    if (!rd16(m, parent + 0x3Eu)) /* 0x0C77EC–0x0C77F4 */
        wr32(m, effect, 0u);
    /* 0x0C77F6 restore saved registers and return. */
    r->a[0] = rd32(m, r->a[7] + 0u);
    r->a[7] = sp + 4u;
    return 0;
}
