/* ROM 0x03B86C: accumulate three long fields of the A4 record into the three
 * preceding long fields (A4+0x18 -> A4+0x08, A4+0x1C -> A4+0x0C,
 * A4+0x20 -> A4+0x10); only D0 is clobbered. */
#include "gl_auto.h"

int Gl_03B86C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0;

    /* 0x03B86C  move.l $18(a4),d0 */
    d0 = rd32(m, a4 + 0x18u);
    r->d[0] = d0;
    /* 0x03B870  add.l d0,$8(a4) */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0);

    /* 0x03B874  move.l $1c(a4),d0 */
    d0 = rd32(m, a4 + 0x1Cu);
    r->d[0] = d0;
    /* 0x03B878  add.l d0,$c(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);

    /* 0x03B87C  move.l $20(a4),d0 */
    d0 = rd32(m, a4 + 0x20u);
    r->d[0] = d0;
    /* 0x03B880  add.l d0,$10(a4) */
    wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + d0);

    /* 0x03B884  rts */
    r->a[7] = sp + 4u;
    return 0;
}
