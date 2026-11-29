/* ROM 0x157CAA: clear two fields at A0+0xBA and A0+0x56, decrement two others at A0+0x46 and A0+0x4A */
#include "ea_auto.h"

int Ea_157CAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = rd32(m, r->a[4] + 0x40u);
    wr16(m, a0 + 0xBAu, 0u);
    wr16(m, a0 + 0x56u, 0u);
    wr16(m, a0 + 0x46u, rd16(m, a0 + 0x46u) - 0x10u);
    wr16(m, a0 + 0x4Au, rd16(m, a0 + 0x4Au) - 0x8u);
    r->a[0] = a0;
    r->a[7] += 4u;
    return 0;
}
