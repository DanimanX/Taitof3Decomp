/* ROM 0x0A827A: clear the two low flag bits of the byte at A4+0x5E and return
 * (two memory bit-field clears, then rts; no register but A7 changes).
 *
 *   0A827A  bfclr $5e(a4){7:1}   ; field offset 7 from the MSB of the byte = bit 0
 *   0A8280  bfclr $5e(a4){6:1}   ; field offset 6 from the MSB of the byte = bit 1
 *   0A8286  rts
 *
 * ROM bytes: ecec 01c1 005e | ecec 0181 005e | 4e75.  Only Work RAM at
 * A4+0x5E changes; the caller's registers ride through untouched. */
#include "ea_auto.h"

int Ea_0A827A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    /* 0x0A827A bfclr $5e(a4){7:1}: clear bit 0 of the byte (mask 0x01) */
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) & 0xFEu));

    /* 0x0A8280 bfclr $5e(a4){6:1}: clear bit 1 of the byte (mask 0x02) */
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) & 0xFDu));

    r->a[7] = sp + 4u;                              /* 0x0A8286 rts pops the caller's PC */
    return 0;
}
