/* ROM 0x05C068: install the trail tick, reset its counters, and run it. */
#include "gl_auto.h"

int Gl_05C068(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    wr32(m, a4 + 4u, 0x05C078u);               /* 0x05C068 move.l #$5c078,$4(a4) */
    wr8(m, a4 + 0x36u, 0u);                    /* 0x05C070 sf.b $36(a4) */
    wr8(m, a4 + 0x37u, 0u);                    /* 0x05C074 sf.b $37(a4) */
    if (rd16(m, a4 + 0x34u) != rd16(m, rd32(m, a4 + 0x3Cu)))
        r->d[1] = (uint16_t)r->d[1];           /* 0x05C0C0 moveq clears the upper word */
    return Gl_05C078(m, r);                    /* 0x05C078 fallthrough */
}
