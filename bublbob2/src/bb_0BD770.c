/* ROM 0x0BD770: walk one step D5 (16.16) in the facing direction of the
 * enemy A6 (+0x66: 0 right, else left) and set the sprite flip bit 0 of +3
 * to match. */
#include "bb_auto.h"

int Bb_0BD770(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x66u) == 0u) {            /* 0x0BD770 tst.b $66(a6) */
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) + r->d[5]); /* 0x0BD776 */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~1u)); /* 0x0BD77A */
    } else {
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) - r->d[5]); /* 0x0BD782 */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 1u)); /* 0x0BD786 */
    }
    r->a[7] += 4u;                             /* rts */
    return 0;
}
