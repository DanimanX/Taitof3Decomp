/* ROM 0x0B06C4: Increment word counter +0x68(A4). */
#include "gl_auto.h"

int Gl_0B06C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[4] + 0x68u;
    uint16_t v = (uint16_t)(rd16(m, addr) + 1u);    /* 0x0B06C4 addq.w #$1, $68(a4) */

    wr16(m, addr, v);
    r->a[7] += 4u;                                  /* 0x0B06C8 rts */
    return 0;
}
