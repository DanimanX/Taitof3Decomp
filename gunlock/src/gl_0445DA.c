/* ROM 0x0445DA: integrate sub-block velocity A4+0x18/+0x1C into position A4+0x08/+0x0C. */
#include "gl_auto.h"

int Gl_0445DA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;

    d0 = rd32(m, a4 + 0x18u);                      /* 0x0445DA movem.l $18(a4),d0-d1 */
    d1 = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0); /* 0x0445E0 add.l d0,$8(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d1); /* 0x0445E4 add.l d1,$c(a4) */
    r->d[0] = d0;
    r->d[1] = d1;

    r->a[7] += 4u;                                 /* 0x0445E8 rts */
    return 0;
}
