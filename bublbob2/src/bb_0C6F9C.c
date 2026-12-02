/* ROM 0x0C6F9C: move a projectile with a vertical oscillation and clear the parent’s flag on a wall hit. */
#include "bb_auto.h"

int Bb_0C6F9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t effect = r->a[6], sp = r->a[7];

    push_long(m, r, r->a[0]); /* 0x0C6F9C */
    uint32_t parent = rd32(m, effect + 0x30u); /* 0x0C6FA0 */
    r->a[0] = parent;
    if (rd8(m, effect + 1u) & 2u) { /* 0x0C6FA4–0x0C6FAA */
        wr8(m, parent + 0x61u, rd8(m, parent + 0x61u) & ~0x10u); /* 0x0C6FAC */
        wr32(m, effect, 0u); /* 0x0C6FB2 */
    } else {
        r->d[0] = rd32(m, effect + 0x2Cu); /* 0x0C6FB6 */
        wr32(m, effect + 6u, rd32(m, effect + 6u) + r->d[0]); /* 0x0C6FBA */
        uint16_t y = rd16(m, effect + 0xAu);
        if (rd8(m, effect + 0x23u)) /* 0x0C6FBE–0x0C6FC2 */
            wr16(m, effect + 0xAu, y - 1u); /* 0x0C6FC4 */
        else
            wr16(m, effect + 0xAu, y + 1u); /* 0x0C6FCA */

        uint8_t timer = (uint8_t)(rd8(m, effect + 0x24u) - 1u); /* 0x0C6FCE */
        wr8(m, effect + 0x24u, timer);
        if (timer & 0x80u) { /* 0x0C6FD2 */
            wr8(m, effect + 0x24u, 4u); /* 0x0C6FD4 */
            wr8(m, effect + 0x23u, rd8(m, effect + 0x23u) ^ 1u); /* 0x0C6FDA */
        }
        push_long(m, r, effect); /* 0x0C6FE0 */
        push_long(m, r, 0x0C6FE8u); /* 0x0C6FE2 */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u; /* 0x0C6FE8 */
    }
    r->a[0] = rd32(m, sp - 4u); /* 0x0C6FEC */
    r->a[7] = sp + 4u; /* 0x0C6FF0 */
    return 0;
}
