/* ROM 0x0C7FCE: Reset the following effect animation when the parent changes state. */
#include "bb_auto.h"

int Bb_0C7FCE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t effect = r->a[6], parent = r->a[0];
    uint8_t state = rd8(m, parent + 0x61u);
    r->d[0] = rd8(m, effect + 0x23u); /* 0x0C7FCE–0x0C7FD0 */
    if (r->d[0] != state) { /* 0x0C7FD4–0x0C7FD8 */
        wr8(m, effect + 0x23u, state); /* 0x0C7FDA */
        r->d[0] = rd8(m, parent + 0x61u); /* 0x0C7FE0–0x0C7FE2 */
        wr32(m, effect + 0x38u, rd32(m, 0x0C7FFCu + r->d[0] * 4u)); /* 0x0C7FE6–0x0C7FEE */
        wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C7FF0 */
        wr16(m, effect + 0x3Cu, 0u); /* 0x0C7FF6 */
    }
    r->a[7] += 4u; /* 0x0C7FFA */
    return 0;
}
