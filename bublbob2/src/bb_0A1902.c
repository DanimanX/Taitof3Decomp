/* ROM 0x0A1902: display sprite tile 0x0745 and schedule the next animation step. */
#include "bb_auto.h"

int Bb_0A1902(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sprite = r->a[3];
    uint32_t task = r->a[6];

    wr16(m, sprite + 4u, 0x0745u); /* 0x0A1902 */
    wr16(m, task + 8u, 0xB6u);     /* 0x0A1908 */
    wr32(m, task + 4u, 0x000A1918u); /* 0x0A190E */
    r->a[7] += 4u;                     /* 0x0A1916 rts */
    return 0;
}
