/* ROM 0x09971C: set state handler pointer (A6) to 0x00099724. */
#include "pb_auto.h"

int Pb_09971C(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[6], 0x00099724u);              /* 0x09971C move.l #$99724, (a6) */
    r->a[7] += 4u;                              /* 0x099722 rts */
    return 0;
}
