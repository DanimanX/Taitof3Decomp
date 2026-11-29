/* ROM 0x0C656E: dispatcher entry index 2 (layer slot 1) -- copy the slot's two
 * position words (A4+0x1C, A4+0x1E) into the mirror pair at A5+0x1CA4 and
 * A5-0x7EFE (= 0x409CA4 / 0x400102).
 *
 *   0C656E  move.w  $1c(a4),$1ca4(a5)     ; A5+0x1CA4 <- A4+0x1C
 *   0C6574  move.w  $1e(a4),-$7efe(a5)    ; A5-0x7EFE <- A4+0x1E
 *   0C657A  rts
 *
 * No register changes; only those two Work RAM words are written.
 * (A5 = 0x408000, so the destinations are 0x409CA4 and 0x400102.) */
#include "ea_auto.h"

int Ea_0C656E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    wr16(m, a5 + 0x1CA4u, rd16(m, a4 + 0x1Cu));   /* 0x0C656E */
    wr16(m, a5 - 0x7EFEu, rd16(m, a4 + 0x1Eu));   /* 0x0C6574 */

    r->a[7] = sp + 4u;                            /* 0x0C657A rts */
    return 0;
}
