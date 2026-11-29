/* ROM 0x0B00B4: mark the actor at A4 as supported — set bit 0 of the flag byte
 * at A4+0xAD (the same "on ground" byte 0x0B0044 toggles and 0x0B004C clears)
 * and return:
 *
 *   0B00B4  bset.b #$0,$ad(a4)
 *   0B00BA  bra.b  $b00ca
 *   0B00CA  rts
 *
 * The bra skips the sibling entry at 0B00BC (bftst $5e(a4){6:1} / bne / bclr.b),
 * so this path only ever sets the bit; no register other than SP changes. */
#include "ea_auto.h"

int Ea_0B00B4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr8(m, a4 + 0xADu, (uint8_t)(rd8(m, a4 + 0xADu) | 1u)); /* 0x0B00B4 bset.b #0 */
    r->a[7] += 4u;                                          /* 0x0B00CA rts */
    return 0;
}
