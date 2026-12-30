/* ROM 0x099556: set continue-screen state handler A5+0x30D6 to 0x099560. */
#include "pb_auto.h"

int Pb_099556(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr32(m, a5 + 0x30D6u, 0x00099560u);             /* 0x099556 move.l #$99560, $30d6(a5) */
    r->a[7] += 4u;                                  /* 0x09955E rts */
    return 0;
}
