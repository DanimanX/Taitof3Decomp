/* ROM 0x0A1A24: set sprite A3 tile to 0x078C and schedule 0x0A1A3A on task A6 after 0xB6 ticks. */
#include "bb_auto.h"

int Bb_0A1A24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sprite = r->a[3];
    uint32_t task = r->a[6];

    wr16(m, sprite + 4u, 0x078Cu);     /* 0x0A1A24 */
    wr16(m, task + 8u, 0x00B6u);       /* 0x0A1A2A */
    wr32(m, task + 4u, 0x000A1A3Au);   /* 0x0A1A30 */
    r->a[7] += 4u;                     /* 0x0A1A38 rts */
    return 0;
}
