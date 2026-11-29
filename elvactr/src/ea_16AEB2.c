/* ROM 0x16AEB2: set one flag bit in the object record at A4 — bit 10 of the
 * 16-bit field at A4+0x5E (bit 0 = MSB of the byte at A4+0x5E, so bit 10 is
 * bit 5 of the byte at A4+0x5F). Nothing else changes; no condition codes. */
#include "ea_auto.h"

int Ea_16AEB2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr8(m, a4 + 0x5Fu, (uint8_t)(rd8(m, a4 + 0x5Fu) | 0x20u)); /* 0x16AEB2 bfset $5e(A4){10:1} */

    r->a[7] += 4u;                                             /* 0x16AEB8 rts */
    return 0;
}
