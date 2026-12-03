/* ROM 0x0A1CD8: set sprite A3 tile to 0x0EB1 and schedule 0x0A1CEE on task A6 after 0x1D ticks. */
#include "bb_auto.h"

int Bb_0A1CD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sprite = r->a[3];
    uint32_t task = r->a[6];

    wr16(m, sprite + 4u, 0x0EB1u);     /* 0x0A1CD8 */
    wr16(m, task + 8u, 0x001Du);       /* 0x0A1CDE */
    wr32(m, task + 4u, 0x000A1CEEu);   /* 0x0A1CE4 */
    r->a[7] += 4u;                     /* 0x0A1CEC rts */
    return 0;
}
