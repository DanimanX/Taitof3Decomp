/* ROM 0x08FD32: clear flag A5+0x2FEC and state index A5+0x2FE8. */
#include "pb_auto.h"

int Pb_08FD32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr8(m, a5 + 0x2FECu, 0u);                       /* 0x08FD32 sf.b $2fec(a5) */
    wr16(m, a5 + 0x2FE8u, 0u);                      /* 0x08FD36 clr.w $2fe8(a5) */
    r->a[7] += 4u;                                  /* 0x08FD3A rts */
    return 0;
}
