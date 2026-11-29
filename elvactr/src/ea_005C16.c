/* ROM 0x005C16: advance the global LCG at A5-0x785E (seed = seed*7+5) and copy
 * the new seed's high word into the 16-bit field at 0xEE(A4).
 *
 *   005C16  jsr $1338.w                       -> D0 = swap(seed*7+5), seed stored
 *   005C1A  move.w -$785e(a5), $ee(a4)        -> word 0xEE(A4) = seed high word
 *   005C20  rts
 *
 * Nothing is pushed past the callee's own frame; A5 and A4 are untouched. */
#include "ea_auto.h"

int Ea_005C16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    push_long(m, r, 0x005C1Au);                    /* 0x005C16 jsr $1338.w */
    Ea_001338(m, r);                               /* pops its return address */

    wr16(m, r->a[4] + 0x00EEu,                     /* 0x005C1A */
         rd16(m, a5 - 0x785Eu));                   /*   -$785e(a5) = A5+0x87A2 */

    r->a[7] = sp + 4u;                             /* 0x005C20 rts */
    return 0;
}
