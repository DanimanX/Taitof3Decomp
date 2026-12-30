/* ROM 0x08E1F4: set object task pointer (A6) to 0x08E1FC. */
#include "pb_auto.h"

int Pb_08E1F4(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[6], 0x0008E1FCu);                  /* 0x08E1F4 move.l #$8e1fc, (a6) */
    r->a[7] += 4u;                                  /* 0x08E1FA rts */
    return 0;
}
