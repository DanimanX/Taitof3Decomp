/* ROM 0x05C000: add the displacement in D0-D2 to the object and draw it. */
#include "gl_auto.h"

int Gl_05C000(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    wr32(m, a4 + 8u, rd32(m, a4 + 8u) + r->d[0]);     /* 0x05C000 add.l d0,$8(a4) */
    wr32(m, a4 + 0xCu, rd32(m, a4 + 0xCu) + r->d[1]); /* 0x05C004 add.l d1,$c(a4) */
    wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + r->d[2]); /* 0x05C008 add.l d2,$10(a4) */
    r->d[3] = 0x22u;                                  /* 0x05C00C moveq #$22,d3 */
    return Gl_05BD78(m, r);                           /* 0x05C00E bra.w $5bd78 */
}
