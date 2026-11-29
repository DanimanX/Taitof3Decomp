/* ROM 0x154834: flip the object's mirror flag.  eori.w #$FFFF toggles every
 * bit of the 16-bit word at A4+0xBA (the flag that 0x154842/0x1548F8 read to
 * pick the mirrored spawn offsets) and bchg.b #0 toggles bit 0 of the byte at
 * A4+0xAD.  No registers change except the rts popping the return address.
 *
 *   154834  eori.w #$ffff,$ba(a4)
 *   15483A  bchg.b #$0,$ad(a4)
 *   154840  rts
 */
#include "ea_auto.h"

int Ea_154834(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    wr16(m, a4 + 0x00BAu, (uint16_t)(rd16(m, a4 + 0x00BAu) ^ 0xFFFFu)); /* 0x154834 */
    wr8(m, a4 + 0x00ADu, (uint8_t)(rd8(m, a4 + 0x00ADu) ^ 0x01u));      /* 0x15483A */

    r->a[7] = sp + 4u;                                                   /* 0x154840 rts */
    return 0;
}
