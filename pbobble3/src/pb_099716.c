/* ROM 0x099716: clear the routine pointer at A5+0x30D6 and return. */
#include "pb_auto.h"

int Pb_099716(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr32(m, a5 + 0x30D6u, 0u);                      /* 0x099716 clr.l $30d6(a5) */
    r->a[7] += 4u;                                  /* 0x09971A rts */
    return 0;
}
