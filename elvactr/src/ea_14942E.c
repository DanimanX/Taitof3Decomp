/* ROM 0x14942E: select the stage's script pointer for the low nibble of the
 * stage phase word at A5-0x6104 (0x401EFC), clearing the A5+0x372A counter:
 *
 *   14942E  clr.w $372a(a5)
 *   149432  move.w -$6104(a5),d0 ; andi.w #$f,d0
 *   14943A  move.l $149446(pc,d0.w),$372c(a5)   (table at 0x149446, index*4)
 *   149440  nop ; 149442 nop ; 149444 rts
 *
 * The 16-entry table holds the per-phase script headers 0x1494CC, 0x149A5E,
 * 0x14A5C0, 0x14AC02, 0x14B694, 0x14C176 and the empty stubs 0x14CCA8..BA.
 * D0 keeps the masked index in its low word. */
#include "ea_auto.h"

int Ea_14942E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;
    uint32_t index;

    wr16(m, a5 + 0x372Au, 0x0000u);                /* 0x14942E clr.w */

    d0 = r->d[0];
    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)(rd16(m, a5 - 0x6104u) & 0x000Fu); /* 0x149432 / 0x149436 */
    r->d[0] = d0;

    index = d0 & 0xFu;
    wr32(m, a5 + 0x372Cu, rd32(m, 0x149446u + index * 4u)); /* 0x14943A */

    r->a[7] += 4u;                                 /* 0x149444 rts */
    return 0;
}
