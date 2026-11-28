/* ROM 0x0B0044: toggle bit 0 of the byte at A4+0xAD */
#include "ea_auto.h"

int Ea_0B0044(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint8_t v;

    v = rd8(m, a4 + 0xADu);          /* 0x0B0044 */
    v ^= 1;
    wr8(m, a4 + 0xADu, v);

    r->a[7] = sp + 4u;               /* 0x0B004A */
    return 0;
}
