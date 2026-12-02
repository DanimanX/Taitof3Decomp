/* ROM 0x0C7DC6: count down to the next animation and clear the effect if its parent disappears. */
#include "bb_auto.h"

static void animate(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, r->a[6]);
    push_long(m, r, ret);
    Bb_0431AE(m, r);
    r->a[7] += 4u;
}

int Bb_0C7DC6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x0101u); /* 0x0C7DC6 */
    uint32_t effect = r->a[6];

    uint16_t timer = (uint16_t)(rd16(m, effect + 0x24u) - 1u);
    wr16(m, effect + 0x24u, timer); /* 0x0C7DCA */
    if (timer & 0x8000u) { /* 0x0C7DCE */
        wr32(m, r->a[4], 0x0C7E14u); /* 0x0C7DD0 */
        uint8_t variant = rd8(m, effect + 0x26u); /* 0x0C7DD6–0x0C7DDE */
        if (variant) {
            r->d[0] = variant;
            wr32(m, effect + 0x38u, rd32(m, 0x0C7D5Au + 4u * variant)); /* 0x0C7DE2 */
            wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C7DEA */
            wr16(m, effect + 0x3Cu, 0u); /* 0x0C7DF0 */
        }
    }
    animate(m, r, 0x0C7DFCu); /* 0x0C7DF4–0x0C7DFC */
    uint32_t parent = r->a[0] = rd32(m, effect + 0x30u); /* 0x0C7E00 */
    if (!rd16(m, parent + 0x3Eu)) /* 0x0C7E04–0x0C7E0C */
        wr32(m, effect, 0u);
    /* 0x0C7E0E restore saved registers and return. */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;
    return 0;
}
