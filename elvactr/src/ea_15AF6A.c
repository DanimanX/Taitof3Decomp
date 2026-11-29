/* ROM 0x15AF6A: set A0 to 0x15AFDC, store it at A4+0xDA, and copy the word at A0+2 to A4+0xD8 */
#include "ea_auto.h"

int Ea_15AF6A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x15AFDCu;
    uint32_t a4 = r->a[4];

    r->a[0] = a0;
    wr32(m, a4 + 0xDAu, a0);
    wr16(m, a4 + 0xD8u, rd16(m, a0 + 2u));

    r->a[7] = r->a[7] + 4u;
    return 0;
}
