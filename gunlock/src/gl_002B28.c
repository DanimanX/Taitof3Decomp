/* ROM 0x002B28: Reset palette command queue write pointer at A5-0x5DA4 (0x40225C) to 0x40159C */
#include "gl_auto.h"

int Gl_002B28(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[5] - 0x5DA4u, 0x0040159Cu);            /* 0x002B28 move.l #$40159c, -$5da4(a5) */
    r->a[7] += 4u;                                      /* 0x002B30 rts */
    return 0;
}
