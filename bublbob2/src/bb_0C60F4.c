/* ROM 0x0C60F4: shrink the projectile and switch it to its traveling state when its size underflows.
 * Fixed: d0 = the step byte (moveq #0 / move.b $26(a6)) before the 0x0431AE call. */
#include "bb_auto.h"

static void animate(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, r->a[6]);
    push_long(m, r, ret);
    Bb_0431AE(m, r);
    r->a[7] += 4u;
}

int Bb_0C60F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x0101u); /* 0x0C60F4 */
    uint32_t effect = r->a[6];

    uint8_t step = rd8(m, effect + 0x26u); /* 0x0C60F8–0x0C60FA */
    r->d[0] = step;                        /* 0x0C60F8 moveq #$0,d0 ; 0x0C60FA move.b */
    wr8(m, effect + 0x11u, rd8(m, effect + 0x11u) - step); /* 0x0C60FE */
    uint8_t size = (uint8_t)(rd8(m, effect + 0x10u) - step);
    wr8(m, effect + 0x10u, size); /* 0x0C6102 */
    if (size & 0x80u) { /* 0x0C6106 */
        wr16(m, effect + 0x10u, 0u); /* 0x0C6108 */
        wr32(m, r->a[4], 0x0C614Au); /* 0x0C610C */
        wr16(m, effect + 0x10u, 0x7C7Cu); /* 0x0C6112 */
        wr32(m, effect + 0x38u, 0x0C33BCu); /* 0x0C6118 */
        wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C6120 */
        wr16(m, effect + 0x3Cu, 0u); /* 0x0C6126 */
    }
    animate(m, r, 0x0C6132u); /* 0x0C612A–0x0C6132 */
    uint32_t parent = rd32(m, effect + 0x30u); /* 0x0C6136 */
    if (rd16(m, parent + 0x3Eu) == 0u) /* 0x0C613A–0x0C6142 */
        wr32(m, effect, 0u);
    /* 0x0C6144 restore saved registers and return. */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;
    return 0;
}
