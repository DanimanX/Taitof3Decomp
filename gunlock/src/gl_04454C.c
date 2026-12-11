/* ROM 0x04454C: damp sub-block velocity A4+0x18/+0x1C by 1/16 and integrate into position A4+0x08/+0x0C. */
#include "gl_auto.h"

int Gl_04454C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;

    d0 = rd32(m, a4 + 0x18u);                      /* 0x04454C movem.l $18(a4),d0-d1 */
    d1 = rd32(m, a4 + 0x1Cu);
    d0 = (uint32_t)((int32_t)d0 >> 4);             /* 0x044552 asr.l #4,d0 */
    d1 = (uint32_t)((int32_t)d1 >> 4);             /* 0x044554 asr.l #4,d1 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) - d0); /* 0x044556 sub.l d0,$18(a4) */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) - d1); /* 0x04455A sub.l d1,$1c(a4) */

    /* 0x04455E bra.b $445da (0x0445DA not in gl_auto.h) */
    d0 = rd32(m, a4 + 0x18u);                      /* 0x0445DA movem.l $18(a4),d0-d1 */
    d1 = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0); /* 0x0445E0 add.l d0,$8(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d1); /* 0x0445E4 add.l d1,$c(a4) */
    r->d[0] = d0;
    r->d[1] = d1;

    r->a[7] += 4u;                                 /* 0x0445E8 rts */
    return 0;
}
