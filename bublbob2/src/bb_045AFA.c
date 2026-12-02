/* ROM 0x045AFA: install the default input port addresses for both players. */
#include "bb_auto.h"

int Bb_045AFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    wr32(m, a5 - 0x7910u, 0x4A0007u);             /* 0x045AFA */
    wr32(m, a5 - 0x790Cu, 0x4A0003u);             /* 0x045B02 */
    wr32(m, a5 - 0x78FCu, 0x4A0007u);             /* 0x045B0A */
    wr32(m, a5 - 0x78F8u, 0x4A0003u);             /* 0x045B12 */
    if (rd16(m, a5 + 0x4A0u) == 2u)               /* 0x045B1A-0x045B20 */
        return -1;                                /* 0x045B22 branches to itself */
    r->a[7] += 4u;                                /* 0x045B24 */
    return 0;
}
