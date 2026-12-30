/* ROM 0x040010: clear the 16-bit field at A5-0x0504. */
#include "pb_auto.h"

int Pb_040010(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[5] - 0x0504u, 0u);                 /* 0x040010 clr.w -$504(a5) */
    r->a[7] += 4u;                                  /* 0x040014 rts */
    return 0;
}
