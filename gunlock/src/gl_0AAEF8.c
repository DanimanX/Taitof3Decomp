/* ROM 0x0AAEF8: Advance object A4 state callback pointer +0x4(A4) to 0x000AAF02. */
#include "gl_auto.h"

int Gl_0AAEF8(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 4u, 0x000AAF02u);             /* 0x0AAEF8 move.l #$aaf02, $4(a4) */
    r->a[7] += 4u;                                  /* 0x0AAF00 rts */
    return 0;
}
