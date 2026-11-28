/* ROM 0x0BFA38: copy two 16-bit fields from A4+0xA0/0xA4 to A4+0xCA/0xCC */
#include "ea_auto.h"

int Ea_0BFA38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t v;

    v = rd16(m, a4 + 0x00A0u);               /* 0x0BFA38 move.w 0xA0(a4), 0xCA(a4) */
    wr16(m, a4 + 0x00CAu, v);

    v = rd16(m, a4 + 0x00A4u);               /* 0x0BFA3E move.w 0xA4(a4), 0xCC(a4) */
    wr16(m, a4 + 0x00CCu, v);

    r->a[7] = sp + 4u;                       /* 0x0BFA44 rts pops return address */
    return 0;
}
