/* ROM 0x16D0CE: set bit 0 of the facing-flag byte A4+0xAD (the "faces right"
 * flag of a floor-walking actor, also set/cleared by 0x0A80A4), then return.
 * Reached by bsr from the actor state tails 0x16D0BA / 0x16D6B6 / 0x16D6C8;
 * byte operation, so bits 1..7 of the flag keep their value. */
#include "ea_auto.h"

int Ea_16D0CE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    /* 0x16D0CE bset.b #$0, $ad(a4) */
    wr8(m, a4 + 0xADu, (uint8_t)(rd8(m, a4 + 0xADu) | 0x01u));

    r->a[7] += 4u;                                 /* 0x16D0D4 rts */
    return 0;
}
