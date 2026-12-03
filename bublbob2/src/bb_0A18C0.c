/* ROM 0x0A18C0: display sprite tile 0x0714 and schedule the next animation step. */
#include "bb_auto.h"

int Bb_0A18C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sprite = r->a[3];
    uint32_t task = r->a[6];

    wr16(m, sprite + 4u, 0x0714u); /* 0x0A18C0 */
    wr16(m, task + 8u, 0x03u);     /* 0x0A18C6 */
    wr32(m, task + 4u, 0x000A18D6u); /* 0x0A18CC */
    r->a[7] += 4u;                     /* 0x0A18D4 rts */
    return 0;
}
