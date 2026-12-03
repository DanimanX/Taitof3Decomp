/* ROM 0x00E6AC: clear the attached sprite's active bit. */
#include "bb_auto.h"

int Bb_00E6AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sprite = r->a[4];

    wr8(m, sprite, rd8(m, sprite) & ~4u);      /* 0x00E6AC */
    r->a[7] += 4u;                             /* 0x00E6B0 */
    return 0;
}
