/* ROM 0x0ED782: queue a timed callback in the first free of eight slots. */
#include "bb_auto.h"

int Bb_0ED782(const f3mem_t *m, f3regs_t *r)
{
    uint32_t slot = r->a[5] - 0x7964u;          /* 0x0ED782 */
    uint32_t frame = r->a[6];
    uint16_t remaining = 7u;                  /* 0x0ED786 */

    do {
        slot += 8u;                           /* 0x0ED788 */
        if (rd8(m, slot) == 0u)               /* 0x0ED78A */
            break;
    } while (remaining-- != 0u);              /* 0x0ED78C */

    r->a[0] = slot;
    r->d[0] = remaining;
    if (remaining == 0xFFFFu) {               /* 0x0ED790 */
        wr32(m, frame - 8u, 0xFFFFFFFFu);     /* 0x0ED792 */
    } else {
        wr8(m, slot, 0xFFu);                  /* 0x0ED79C */
        wr32(m, slot + 4u, rd32(m, frame + 0xCu)); /* 0x0ED79E */
        wr16(m, slot + 2u, rd16(m, frame + 0x10u)); /* 0x0ED7A4 */
        wr8(m, slot + 1u, rd8(m, r->a[5] - 0x7EDDu)); /* 0x0ED7AA */
        wr32(m, frame - 8u, 0u);              /* 0x0ED7B0 */
    }
    r->a[7] += 4u;                            /* 0x0ED79A / 0x0ED7B4 */
    return 0;
}
