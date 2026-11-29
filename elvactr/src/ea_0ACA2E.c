/* ROM 0x0ACA2E: toggle bit 0 of the object flag byte at A4+0xAD */
#include "ea_auto.h"

int Ea_0ACA2E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint8_t v;

    v = rd8(m, a4 + 0xADu);           /* 0x0ACA2E bchg.b #$0, $ad(a4) */
    v ^= 1u;
    wr8(m, a4 + 0xADu, v);

    r->a[7] = sp + 4u;                /* 0x0ACA34 rts */
    return 0;
}
