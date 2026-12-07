/* ROM 0x0A813A: clear bit 2 (bfclr {5:1}) of byte at A4+0x5E, set A4+0x1C to 0xA8DB4, set A4+0x20 to A4+0x34, clear word at A4+0x44 */
#include "ea_auto.h"

int Ea_0A813A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    wr8(m, a4 + 0x5Eu, rd8(m, a4 + 0x5Eu) & ~0x04u); /* 0x0A813A bfclr $5e(a4){5:1} */
    wr32(m, a4 + 0x1Cu, 0x000A8DB4u);                 /* 0x0A8140 move.l */
    r->a[0] = a4 + 0x34u;                             /* 0x0A8148 lea.l */
    wr32(m, a4 + 0x20u, r->a[0]);                     /* 0x0A814C move.l */
    wr16(m, a4 + 0x44u, 0u);                          /* 0x0A8150 clr.w */

    r->a[7] = sp + 4u;                                /* rts pops return address */
    return 0;
}
