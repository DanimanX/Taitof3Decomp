/* ROM 0x04B888: read word from script pointer A0+, add A4+0x148, store to A4+0x146, and save A0 to A4+0x14C */
#include "gl_auto.h"

int Gl_04B888(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = r->a[0];
    uint16_t d0;

    /* 0x04B888  move.w (a0)+, d0 */
    d0 = rd16(m, a0);
    a0 += 2u;
    r->a[0] = a0;

    /* 0x04B88A  add.w $148(a4), d0 */
    d0 = (uint16_t)(d0 + rd16(m, a4 + 0x0148u));
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;

    /* 0x04B88E  move.w d0, $146(a4) */
    wr16(m, a4 + 0x0146u, d0);

    /* 0x04B892  move.l a0, $14c(a4) */
    wr32(m, a4 + 0x014Cu, a0);

    /* 0x04B896  rts */
    r->a[7] += 4u;
    return 0;
}
