/* ROM 0x16AF34: drop this elevator car's rider bookkeeping: clear bit 8 of the
 * flags word at A4+0x5E (the 0x0080 bit, i.e. bit 7 of the byte at A4+0x5F) and
 * zero the shared rider counter at A5+0x4E00 (0x40CE00).
 *
 *   16AF34  bfclr $5e(a4){8:1}     ; offset 8 from the MSB of the word -> 0x0080
 *   16AF3A  clr.w $4e00(a5)       ; 0x40CE00 = 0
 *   16AF3E  rts
 *
 * No callees, no other register is touched. */
#include "ea_auto.h"

int Ea_16AF34(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];

    /* 0x16AF34 bfclr $5e(a4){8:1}: a memory bit-field op clears its bit inside
     * the word holding it, leaving the other 15 bits alone. */
    wr16(m, a4 + 0x005Eu,
         (uint16_t)(rd16(m, a4 + 0x005Eu) & ~0x0080u));

    wr16(m, a5 + 0x4E00u, 0u);                     /* 0x16AF3A clr.w $4e00(a5) */

    r->a[7] += 4u;                                 /* 0x16AF3E rts */
    return 0;
}
