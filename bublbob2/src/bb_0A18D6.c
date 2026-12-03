/* ROM 0x0A18D6: display sprite tile 0x0713 and schedule the next animation step. */
#include "bb_auto.h"

int Bb_0A18D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sprite = r->a[3];
    uint32_t task = r->a[6];

    wr16(m, sprite + 4u, 0x0713u); /* 0x0A18D6 */
    wr16(m, task + 8u, 0x13u);     /* 0x0A18DC */
    wr32(m, task + 4u, 0x000A18ECu); /* 0x0A18E2 */
    r->a[7] += 4u;                     /* 0x0A18EA rts */
    return 0;
}
