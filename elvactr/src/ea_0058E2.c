/* ROM 0x0058E2: toggle bit 0 of the flag byte at A4+0xAD */
#include "ea_auto.h"

int Ea_0058E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x0058E2 bchg.b #$0, $ad(a4) */
    wr8(m, a4 + 0x00ADu, (uint8_t)(rd8(m, a4 + 0x00ADu) ^ 0x01u));

    /* 0x0058E8 rts */
    r->a[7] += 4u;
    return 0;
}
