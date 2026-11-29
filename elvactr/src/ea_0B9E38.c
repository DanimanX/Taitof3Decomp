/* ROM 0x0B9E38: reset object fields, set script ptr 0xB9FBA, then init via 0x3A4A */
#include "ea_auto.h"

int Ea_0B9E38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x90u, 0u);          /* 0x0B9E38 */
    wr16(m, a4 + 0x56u, 0u);          /* 0x0B9E3C */
    wr32(m, a4 + 0x1Cu, 0xB9FBAu);    /* 0x0B9E42 */
    /* 0x0B9E4A jmp 0x3A4A */
    wr32(m, a4 + 0x0Cu, 0x3A9Au);     /* 0x3A4A */
    wr32(m, a4 + 0x10u, 0x3AA0u);
    wr32(m, a4 + 0x14u, 0x3AA6u);
    wr32(m, a4 + 0x18u, 0x3AACu);
    r->a[0] = a4 + 0x34u;             /* 0x3A6A */
    wr32(m, a4 + 0x20u, r->a[0]);
    r->a[6] = 0x3A7Au;                /* 0x3A72 */
    wr32(m, a4, r->a[6]);
    r->a[7] += 4u;                    /* rts */
    return 0;
}
