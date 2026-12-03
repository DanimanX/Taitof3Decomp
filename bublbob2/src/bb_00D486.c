/* ROM 0x00D486: clear the active bit of three sprite slots. */
#include "bb_auto.h"

int Bb_00D486(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr8(m, a5 - 0x7118u, rd8(m, a5 - 0x7118u) & ~4u); /* 0x00D486 */
    wr8(m, a5 - 0x70F8u, rd8(m, a5 - 0x70F8u) & ~4u); /* 0x00D48C */
    wr8(m, a5 - 0x6BD8u, rd8(m, a5 - 0x6BD8u) & ~4u); /* 0x00D492 */
    r->a[7] += 4u;                                     /* 0x00D498 */
    return 0;
}
