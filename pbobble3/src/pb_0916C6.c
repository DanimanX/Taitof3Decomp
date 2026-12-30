/* ROM 0x0916C6: clear the word state variable at A5-0x03F6 and return. */
#include "pb_auto.h"

int Pb_0916C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 - 0x03F6u, 0u);                      /* 0x0916C6 clr.w -$3f6(a5) */
    r->a[7] += 4u;                                  /* 0x0916CA rts */
    return 0;
}
