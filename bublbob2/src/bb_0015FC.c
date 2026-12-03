/* ROM 0x0015FC: copy player/game state snapshot fields A5+0x6D6C (long) to
 * A5+0x0220 and A5+0x6DA4 (word) to A5+0x0240. */
#include "bb_auto.h"

int Bb_0015FC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr32(m, a5 + 0x0220u, rd32(m, a5 + 0x6D6Cu));     /* 0x0015FC */
    wr16(m, a5 + 0x0240u, rd16(m, a5 + 0x6DA4u));     /* 0x001602 */
    r->a[7] += 4u;                                     /* 0x001608 rts */
    return 0;
}
