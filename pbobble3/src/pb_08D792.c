/* ROM 0x08D792: clear the byte field at A5+0x2FCA. */
#include "pb_auto.h"

int Pb_08D792(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[5] + 0x2FCAu, 0u);                  /* 0x08D792 clr.b $2fca(a5) */
    r->a[7] += 4u;                                  /* 0x08D796 rts */
    return 0;
}
