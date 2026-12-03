/* ROM 0x0A18AA: display sprite tile 0x0713 and schedule the next animation step. */
#include "bb_auto.h"

int Bb_0A18AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sprite = r->a[3];
    uint32_t task = r->a[6];

    wr16(m, sprite + 4u, 0x0713u); /* 0x0A18AA */
    wr16(m, task + 8u, 0x00u);     /* 0x0A18B0 */
    wr32(m, task + 4u, 0x000A18C0u); /* 0x0A18B6 */
    r->a[7] += 4u;                     /* 0x0A18BE rts */
    return 0;
}
