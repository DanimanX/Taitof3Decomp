/* ROM 0x03F2A0: apply the accumulated velocity +0x18/+0x1C to the position
 * +0x08/+0x0C. D0 = the velocity value added last. */
#include "gl_auto.h"

int Gl_03F2A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = rd32(m, a4 + 0x18u);                                     /* 0x03F2A0 move.l $18(a4), d0 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);                /* 0x03F2A4 add.l d0, $8(a4) */
    r->d[0] = rd32(m, a4 + 0x1Cu);                                     /* 0x03F2A8 move.l $1c(a4), d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);                /* 0x03F2AC add.l d0, $c(a4) */

    r->a[7] += 4u;                                                     /* 0x03F2B0 rts */
    return 0;
}
