/* ROM 0x0A1CEE: set sprite A3 tile to 0x11CA and schedule 0x0A1D04 on task A6 after 0x60 ticks. */
#include "bb_auto.h"

int Bb_0A1CEE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sprite = r->a[3];
    uint32_t task = r->a[6];

    wr16(m, sprite + 4u, 0x11CAu);     /* 0x0A1CEE */
    wr16(m, task + 8u, 0x0060u);       /* 0x0A1CF4 */
    wr32(m, task + 4u, 0x000A1D04u);   /* 0x0A1CFA */
    r->a[7] += 4u;                     /* 0x0A1D02 rts */
    return 0;
}
