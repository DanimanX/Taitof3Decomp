/* ROM 0x0C89A2: Follow below the parent and switch handler when the parent flag is set. */
#include "bb_auto.h"

int Bb_0C89A2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t effect = r->a[6];

    push_movem(m, r, 0x0100u); /* 0x0C89A2 */
    r->a[0] = rd32(m, effect + 0x30u); /* 0x0C89A6 */
    if ((rd8(m, r->a[0] + 2u) & 0x20u) != 0u) { /* 0x0C89AA–0x0C89B0 */
        wr32(m, r->a[4], 0xC89DCu); /* 0x0C89B2 */
    }
    wr16(m, effect + 6u, rd16(m, r->a[0] + 6u)); /* 0x0C89B8 */
    wr16(m, effect + 0xAu, rd16(m, r->a[0] + 0xAu)); /* 0x0C89BE */
    wr16(m, effect + 0xAu, rd16(m, effect + 0xAu) - 0xFFD8u); /* 0x0C89C4 */
    push_long(m, r, effect); /* 0x0C89CA */
    push_long(m, r, 0x0C89D2u); /* 0x0C89CC */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u; /* 0x0C89D2 */
    r->a[0] = rd32(m, r->a[7]); /* 0x0C89D6 */
    r->a[7] += 4u;
    r->a[7] += 4u; /* 0x0C89DA */
    return 0;
}
