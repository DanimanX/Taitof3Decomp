/* ROM 0x044540: set sub-block movement handler A4+0x7C to 0x0445DA and integrate velocity into position. */
#include "gl_auto.h"

int Gl_044540(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;

    wr32(m, a4 + 0x7Cu, 0x000445DAu);              /* 0x044540 move.l #$445da,$7c(a4) */

    /* 0x044548 bra.w $445da (0x0445DA not in gl_auto.h) */
    d0 = rd32(m, a4 + 0x18u);                      /* 0x0445DA movem.l $18(a4),d0-d1 */
    d1 = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0); /* 0x0445E0 add.l d0,$8(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d1); /* 0x0445E4 add.l d1,$c(a4) */
    r->d[0] = d0;
    r->d[1] = d1;

    r->a[7] += 4u;                                 /* 0x0445E8 rts */
    return 0;
}
