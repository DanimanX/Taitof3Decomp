/* ROM 0x158F14: clear bit 0 of the two A4-relative flag bytes at +0xAD and
 * +0xCF (the "both off" partner of the single-bit bchg helpers at 0x158F04
 * and 0x158F0C; A4 is the object base):
 *
 *   158F14  bclr.b #$0,$AD(A4)
 *   158F1A  bclr.b #$0,$CF(A4)
 *   158F20  rts
 *
 * bclr on memory is a read-modify-write of one byte: only bits 7..1 survive.
 * No data/address register is touched; the rts pops the return address. */
#include "ea_auto.h"

int Ea_158F14(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr8(m, a4 + 0x00ADu, (uint8_t)(rd8(m, a4 + 0x00ADu) & 0xFEu));  /* 0x158F14 */
    wr8(m, a4 + 0x00CFu, (uint8_t)(rd8(m, a4 + 0x00CFu) & 0xFEu));  /* 0x158F1A */

    r->a[7] += 4u;                                                  /* 0x158F20 rts */
    return 0;
}
