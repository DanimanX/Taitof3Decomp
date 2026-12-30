/* ROM 0x08D53C: clear the 16-bit field at A5+0x2FC8. */
#include "pb_auto.h"

int Pb_08D53C(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[5] + 0x2FC8u, 0u);                 /* 0x08D53C clr.w $2fc8(a5) */
    r->a[7] += 4u;                                  /* 0x08D540 rts */
    return 0;
}
