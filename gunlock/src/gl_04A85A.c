/* ROM 0x04A85A: initialize the sink state of the 0x4A5xx object (handler 0x04A870,
 * vertical speed +0x1C = 0x180, timer +0x60 = 6) and fall into 0x04A870. */
#include "gl_auto.h"

int Gl_04A85A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x04A85A move.l #$4a870, $4(a4) */
    wr32(m, a4 + 4u, 0x0004A870u);
    /* 0x04A862 move.l #$180, $1c(a4) */
    wr32(m, a4 + 0x1Cu, 0x00000180u);
    /* 0x04A86A move.w #$6, $60(a4) */
    wr16(m, a4 + 0x60u, 0x0006u);

    /* 0x04A870 fallthrough */
    return Gl_04A870(m, r);
}
