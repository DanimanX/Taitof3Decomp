/* ROM 0x000A98: stub IRQ handler; return from 68020 format-0 exception frame. */
#include "gl_auto.h"

int Gl_000A98(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->sr = rd16(m, sp);                            /* 0x000A98 rte */
    r->pc = rd32(m, sp + 2u);
    r->a[7] = sp + 8u;
    return 0;
}
