/* ROM 0x00E9DA: clear the active bit of all twelve sprite slots. */
#include "bb_auto.h"

int Bb_00E9DA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sprite = r->a[5] - 0x34B8u;      /* 0x00E9DA */

    for (int slot = 11; slot >= 0; slot--) {   /* 0x00E9DE, 0x00E9E8 */
        wr8(m, sprite, rd8(m, sprite) & ~4u); /* 0x00E9E0 */
        sprite += 0x20u;                      /* 0x00E9E4 */
    }
    r->a[0] = sprite;
    r->d[0] = 0xFFFFu;                        /* 0x00E9E8 */
    r->a[7] += 4u;                            /* 0x00E9EC */
    return 0;
}
