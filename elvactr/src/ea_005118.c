/* ROM 0x005118: reset the seven sprite queues: 0x3CB entries for the ground
 * queue A5+0x1D1C, then 0x30/0x20/0x40 slots for the queues at A5+0x1CF0.. */
#include "ea_auto.h"

int Ea_005118(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 + 0x1CEEu, 0x03CBu);                  /* 005118 */
    wr16(m, a5 + 0x1CFEu, 0x0030u);                  /* 00511E */
    wr32(m, a5 + 0x1D1Cu, 0x0040B4C0u);              /* 005124 */
    wr16(m, a5 + 0x1CFCu, 0x0020u);                  /* 00512C */
    wr32(m, a5 + 0x1D18u, 0x0040B160u);              /* 005132 */
    wr16(m, a5 + 0x1CFAu, 0x0020u);                  /* 00513A */
    wr32(m, a5 + 0x1D14u, 0x0040AF20u);              /* 005140 */
    wr16(m, a5 + 0x1CF8u, 0x0020u);                  /* 005148 */
    wr32(m, a5 + 0x1D10u, 0x0040ACE0u);              /* 00514E */
    wr16(m, a5 + 0x1CF6u, 0x0040u);                  /* 005156 */
    wr32(m, a5 + 0x1D0Cu, 0x0040AAA0u);              /* 00515C */
    wr16(m, a5 + 0x1CF4u, 0x0040u);                  /* 005164 */
    wr32(m, a5 + 0x1D08u, 0x0040A620u);              /* 00516A */
    wr16(m, a5 + 0x1CF2u, 0x0020u);                  /* 005172 */
    wr32(m, a5 + 0x1D04u, 0x0040A1A0u);              /* 005178 */
    wr16(m, a5 + 0x1CF0u, 0x0020u);                  /* 005180 */
    wr32(m, a5 + 0x1D00u, 0x00409F60u);              /* 005186 */
    r->a[7] += 4u;                                   /* 00518E rts */
    return 0;
}
