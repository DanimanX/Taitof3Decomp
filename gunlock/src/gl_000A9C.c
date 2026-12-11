/* ROM 0x000A9C: IRQ3 video-sync handler; set 0x400012 to 0xFF and return from exception. */
#include "gl_auto.h"

int Gl_000A9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    wr8(m, 0x00400012u, 0xFFu);                     /* 0x000A9C st.b $400012.l */
    r->sr = rd16(m, sp);                            /* 0x000AA2 rte */
    r->pc = rd32(m, sp + 2u);
    r->a[7] = sp + 8u;
    return 0;
}
