/* ROM 0x0A19E2: display sprite tile 0x075B and schedule the next animation step. */
#include "bb_auto.h"

int Bb_0A19E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sprite = r->a[3];
    uint32_t task = r->a[6];

    wr16(m, sprite + 4u, 0x075Bu); /* 0x0A19E2 */
    wr16(m, task + 8u, 0x03u);     /* 0x0A19E8 */
    wr32(m, task + 4u, 0x000A19F8u); /* 0x0A19EE */
    r->a[7] += 4u;                     /* 0x0A19F6 rts */
    return 0;
}
