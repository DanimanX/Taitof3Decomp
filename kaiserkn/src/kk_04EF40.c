/* ROM 0x04EF40: set direction flag at A2+0x1D to 0xFF, install 0x04EF4C callback at A2-0xC, and tail-fall into Kk_04EF4C. */
#include "kk_auto.h"

int Kk_04EF40(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr8(m, a2 + 0x1Du, 0xFFu);                                     /* 0x04EF40 st.b $1d(a2) */
    wr32(m, a2 - 0x0Cu, 0x0004EF4Cu);                              /* 0x04EF44 move.l #$4ef4c,-$c(a2) */
    return Kk_04EF4C(m, r);                                        /* 0x04EF4C fall-through to Kk_04EF4C */
}
