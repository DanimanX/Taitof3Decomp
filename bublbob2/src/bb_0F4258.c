/* ROM 0x0F4258: append A0's length-prefixed payload to sound DPRAM and
 * publish the new write index at 0xC00480. */
#include "bb_auto.h"

int Bb_0F4258(const f3mem_t *m, f3regs_t *r)
{
    uint32_t saved[] = { r->d[0], r->d[1], r->a[0], r->a[1], r->a[2] };
    uint32_t sp = r->a[7] - 20u;               /* 0x0F4258 movem.l */

    for (unsigned i = 0; i < 5u; ++i)
        wr32(m, sp + i * 4u, saved[i]);
    r->a[7] = sp;
    r->a[1] = 0xC00000u;                      /* 0x0F425C lea */
    r->d[1] = (saved[1] & 0xFFFF0000u) |
              (rd16(m, r->a[1] + 0x480u) >> 1); /* 0x0F4262-0x0F4266 */
    push_long(m, r, 0x0F426Cu);               /* 0x0F4268 bsr */
    if (Bb_0F449E(m, r) < 0)
        return -1;
    wr16(m, r->a[1] + 0x480u, (uint16_t)(r->d[1] << 1)); /* 0x0F426C-0x0F426E */

    r->d[0] = rd32(m, sp);                    /* 0x0F4272 movem.l */
    r->d[1] = rd32(m, sp + 4u);
    r->a[0] = rd32(m, sp + 8u);
    r->a[1] = rd32(m, sp + 12u);
    r->a[2] = rd32(m, sp + 16u);
    r->a[7] = sp + 24u;                       /* 0x0F4276 rts */
    return 0;
}
