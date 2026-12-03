/* ROM 0x0A18EC: display sprite tile 0x073F and schedule the next animation step. */
#include "bb_auto.h"

int Bb_0A18EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sprite = r->a[3];
    uint32_t task = r->a[6];

    wr16(m, sprite + 4u, 0x073Fu); /* 0x0A18EC */
    wr16(m, task + 8u, 0x13u);     /* 0x0A18F2 */
    wr32(m, task + 4u, 0x000A1902u); /* 0x0A18F8 */
    r->a[7] += 4u;                     /* 0x0A1900 rts */
    return 0;
}
