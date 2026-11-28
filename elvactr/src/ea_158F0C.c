/* ROM 0x158F0C: toggle bit 0 of the byte at A4+0xCF */
#include "ea_auto.h"

int Ea_158F0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint8_t v = rd8(m, a4 + 0xCFu); /* 0x158F0C */
    v ^= 1u;
    wr8(m, a4 + 0xCFu, v);          /* 0x158F0C */
    r->a[7] = r->a[7] + 4u;         /* 0x158F12 */
    return 0;
}
