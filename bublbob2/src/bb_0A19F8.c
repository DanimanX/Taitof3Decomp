/* ROM 0x0A19F8: display sprite tile 0x075A and schedule the next animation step. */
#include "bb_auto.h"

int Bb_0A19F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sprite = r->a[3];
    uint32_t task = r->a[6];

    wr16(m, sprite + 4u, 0x075Au); /* 0x0A19F8 */
    wr16(m, task + 8u, 0x13u);     /* 0x0A19FE */
    wr32(m, task + 4u, 0x000A1A0Eu); /* 0x0A1A04 */
    r->a[7] += 4u;                     /* 0x0A1A0C rts */
    return 0;
}
