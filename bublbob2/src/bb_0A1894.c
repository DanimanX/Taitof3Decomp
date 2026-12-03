/* ROM 0x0A1894: display sprite tile 0x070E and schedule the next animation step. */
#include "bb_auto.h"

int Bb_0A1894(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sprite = r->a[3];
    uint32_t task = r->a[6];

    wr16(m, sprite + 4u, 0x070Eu); /* 0x0A1894 */
    wr16(m, task + 8u, 0x00u);     /* 0x0A189A */
    wr32(m, task + 4u, 0x000A18AAu); /* 0x0A18A0 */
    r->a[7] += 4u;                     /* 0x0A18A8 rts */
    return 0;
}
