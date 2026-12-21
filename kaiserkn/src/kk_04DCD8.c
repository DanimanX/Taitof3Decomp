/* ROM 0x04DCD8: install the stage object's 0x04DCE2 callback. */
#include "kk_auto.h"

int Kk_04DCD8(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[2] - 0x0Cu, 0x0004DCE2u);  /* 0x04DCD8 move.l #$4dce2,-$c(a2) */
    r->a[7] += 4u;                           /* 0x04DCE0 rts */
    return 0;
}
