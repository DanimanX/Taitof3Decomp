/* ROM 0x0C80E2: Position the overhead effect, or retire it on the parent flag. */
#include "bb_auto.h"

int Bb_0C80E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t effect = r->a[6];

    push_movem(m, r, 0x0100u); /* 0x0C80E2 */
    wr8(m, effect + 1u, rd8(m, effect + 1u) | 0x80u); /* 0x0C80E6 */
    r->a[0] = rd32(m, effect + 0x30u); /* 0x0C80EC */
    if ((rd8(m, r->a[0] + 2u) & 0x20u) != 0u) { /* 0x0C80F0–0x0C80F6 */
        wr32(m, effect, 0u); /* 0x0C80F8 */
        goto out; /* 0x0C80FA */
    }
    wr16(m, effect + 6u, rd16(m, r->a[0] + 6u)); /* 0x0C80FC */
    wr16(m, effect + 0xAu, rd16(m, r->a[0] + 0xAu)); /* 0x0C8102 */
    wr16(m, effect + 0xAu, rd16(m, effect + 0xAu) - 0x24u); /* 0x0C8108 */
    push_long(m, r, effect); /* 0x0C810E */
    push_long(m, r, 0x0C8116u); /* 0x0C8110 */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u; /* 0x0C8116 */
out:
    r->a[0] = rd32(m, r->a[7]); /* 0x0C811A */
    r->a[7] += 4u;
    r->a[7] += 4u; /* 0x0C811E */
    return 0;
}
