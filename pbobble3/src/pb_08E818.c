/* ROM 0x08E818: set object task pointer (A6) to 0x08E820. */
#include "pb_auto.h"

int Pb_08E818(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[6], 0x0008E820u);                  /* 0x08E818 move.l #$8e820, (a6) */
    r->a[7] += 4u;                                  /* 0x08E81E rts */
    return 0;
}
