/* ROM 0x0870EE: reset sub-state pointer +0x90 and clear two long fields +0xA0/+0xA4. */
#include "gl_auto.h"

int Gl_0870EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x90u, 0x000870FEu);               /* 0x0870EE move.l #$870fe,$90(a4) */
    wr32(m, a4 + 0xA0u, 0u);                        /* 0x0870F6 clr.l $a0(a4) */
    wr32(m, a4 + 0xA4u, 0u);                        /* 0x0870FA clr.l $a4(a4) */
    r->a[7] += 4u;                                  /* 0x0870FE rts */
    return 0;
}
