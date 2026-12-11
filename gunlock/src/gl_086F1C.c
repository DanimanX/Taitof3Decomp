/* ROM 0x086F1C: reset sub-state pointer +0x70 and clear two long fields +0x80/+0x84. */
#include "gl_auto.h"

int Gl_086F1C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x70u, 0x00086F2Cu);               /* 0x086F1C move.l #$86f2c,$70(a4) */
    wr32(m, a4 + 0x80u, 0u);                        /* 0x086F24 clr.l $80(a4) */
    wr32(m, a4 + 0x84u, 0u);                        /* 0x086F28 clr.l $84(a4) */
    r->a[7] += 4u;                                  /* 0x086F2C rts */
    return 0;
}
