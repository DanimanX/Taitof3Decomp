/* ROM 0x0A1A0E: set sprite A3 tile to 0x078B and schedule 0x0A1A24 on task A6 after 0x13 ticks. */
#include "bb_auto.h"

int Bb_0A1A0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sprite = r->a[3];
    uint32_t task = r->a[6];

    wr16(m, sprite + 4u, 0x078Bu);     /* 0x0A1A0E */
    wr16(m, task + 8u, 0x0013u);       /* 0x0A1A14 */
    wr32(m, task + 4u, 0x000A1A24u);   /* 0x0A1A1A */
    r->a[7] += 4u;                     /* 0x0A1A22 rts */
    return 0;
}
