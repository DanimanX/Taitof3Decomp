/* ROM 0x0C786C: notify the parent when it approaches the effect and clear the effect when the parent is gone. */
#include "bb_auto.h"

int Bb_0C786C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x0103u); /* 0x0C786C */
    uint32_t effect = r->a[6];

    uint32_t parent = r->a[0] = rd32(m, effect + 0x30u); /* 0x0C7870 */
    wr8(m, effect + 0xEu, rd8(m, parent + 0xEu)); /* 0x0C7874 */
    uint16_t dx = (uint16_t)(rd16(m, effect + 6u) - rd16(m, parent + 6u)); /* 0x0C787A–0x0C787E */
    if (dx & 0x8000u) /* 0x0C7882–0x0C7884 */
        dx = (uint16_t)-dx;
    if ((int16_t)dx <= 10) { /* 0x0C7886–0x0C788A */
        uint16_t dy = (uint16_t)(rd16(m, effect + 0xAu) - rd16(m, parent + 0xAu)); /* 0x0C788C–0x0C7890 */
        if (dy & 0x8000u) /* 0x0C7894–0x0C7896 */
            dy = (uint16_t)-dy;
        if ((int16_t)dy < 0x10) { /* 0x0C7898–0x0C789C */
            wr32(m, effect, 0u); /* 0x0C789E */
            wr8(m, parent + 0x6Du, rd8(m, parent + 0x6Du) | 0x10u); /* 0x0C78A0 */
        }
    }
    if (!rd16(m, parent + 0x3Eu)) /* 0x0C78A6–0x0C78AE */
        wr32(m, effect, 0u);
    /* 0x0C78B0 restore saved registers and return. */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;
    return 0;
}
