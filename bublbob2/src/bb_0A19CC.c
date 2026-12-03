/* ROM 0x0A19CC: display sprite tile 0x075A and schedule the next animation step. */
#include "bb_auto.h"

int Bb_0A19CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sprite = r->a[3];
    uint32_t task = r->a[6];

    wr16(m, sprite + 4u, 0x075Au); /* 0x0A19CC */
    wr16(m, task + 8u, 0x00u);     /* 0x0A19D2 */
    wr32(m, task + 4u, 0x000A19E2u); /* 0x0A19D8 */
    r->a[7] += 4u;                     /* 0x0A19E0 rts */
    return 0;
}
